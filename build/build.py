#!/usr/bin/env python3
r"""Build linker_pc.exe (Call of Duty 4: Modern Warfare mod tools) from src with Visual C++ 2005 (VC8 SP1).

    python -I build/build.py --out <empty folder> --vc <VC8 SP1 VC folder>
                             --sdk <Platform SDK folder> --dxsdk <DirectX SDK folder> [--identical]

The tool folders can also come from the environment (LINKER_PC_VC, LINKER_PC_SDK, LINKER_PC_DXSDK).
Everything is described by build/linker_pc.json: all 266 compile units in fixed link order with
their flags and include paths, the link flags and libraries, the minimal mss32.dll import-library
export table (built locally from our own export list with no RAD/Miles files), the pinned SHA-256
hashes of the tool-chain files, and the link-time stamp values of the original image.

The build writes only into --out and produces linker_pc.exe as link.exe and mt.exe write it; its
time stamps, CodeView GUID/age, and checksum differ from the original by design.  With --identical,
the build compiles through C:\trees\cod3-pc\cod3-modtools\cod3src (using a temporary directory
junction when that folder does not already exist, removed again in every case afterwards) so that
embedded __FILE__ assertion strings match the original, also writes linker_pc_identical.exe with
the original link-time stamps and recomputed checksum, and compares its SHA-256 with the original.

The program that is built is never run.  Needs only the Python standard library.
"""
import argparse
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
HIDDEN = 0x08000000 if os.name == 'nt' else 0
JUNCTION_TAG = 0xA0000003


def sha256(path):
    h = hashlib.sha256()
    with open(path, 'rb') as f:
        for chunk in iter(lambda: f.read(1 << 20), b''):
            h.update(chunk)
    return h.hexdigest()


def fail(message):
    print('ERROR: ' + message, file=sys.stderr)
    sys.exit(1)


def verify(root, files, what):
    for name, expected in files.items():
        path = root / name
        if not path.is_file():
            fail('%s: missing %s' % (what, path))
        if sha256(path) != expected:
            fail('%s: %s is not the expected version' % (what, path))


def run(command, cwd, env, log):
    done = subprocess.run([str(c) for c in command], cwd=str(cwd), env=env, stdin=subprocess.DEVNULL,
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT, creationflags=HIDDEN, timeout=1200)
    text = done.stdout.decode('mbcs' if os.name == 'nt' else 'utf-8', 'replace')
    log.write_text(' '.join(str(c) for c in command) + '\n' + text, encoding='utf-8')
    return done.returncode, text


def same_directory(a, b):
    return os.path.normcase(os.path.realpath(a)) == os.path.normcase(os.path.realpath(b))


class SourceAlias:
    r"""Makes ROOT/src visible under C:\trees\cod3-pc\cod3-modtools\cod3src for --identical builds.

    If that path already resolves to ROOT/src, it is used directly without changing the filesystem.
    Otherwise, if C:\trees\cod3-pc does not exist, a temporary directory junction (mklink /J, which
    requires no administrator rights) is created for the compile phase and removed in every case
    afterwards together with any empty parent directories created here."""

    def __init__(self, alias_path, target_src):
        self.leaf = Path(alias_path)
        self.target = Path(target_src).resolve()
        self.created = []

    def __enter__(self):
        if os.path.lexists(self.leaf) and same_directory(self.leaf, self.target):
            return self.leaf
        cod3_root = self.leaf.parents[1]  # C:\trees\cod3-pc
        if os.path.lexists(cod3_root):
            fail('%s already exists and does not point to this source tree; move it away for '
                 '--identical, or build without --identical' % cod3_root)
        parents = [self.leaf.parents[2], cod3_root, self.leaf.parent]
        try:
            for d in parents:
                if not os.path.lexists(d):
                    os.mkdir(d)
                    self.created.append((d, 'dir'))
            done = subprocess.run(
                ['cmd.exe', '/d', '/c', 'mklink', '/J', str(self.leaf), str(self.target)],
                stdin=subprocess.DEVNULL, capture_output=True, creationflags=HIDDEN, timeout=30
            )
            if done.returncode != 0 or not same_directory(self.leaf, self.target):
                out_text = (done.stdout + done.stderr).decode('mbcs', 'replace').strip()
                raise OSError(out_text or ('mklink /J exited with %d' % done.returncode))
            self.created.append((self.leaf, 'junction'))
        except OSError as exc:
            self.__exit__(type(exc), exc, None)
            fail('cannot create %s for --identical (%s).  The original image embeds that path in '
                 '__FILE__ strings; create a user-writable C:\\trees folder once (mklink /J needs '
                 'no administrator rights), or build without --identical' % (self.leaf, exc))
        return self.leaf

    def __exit__(self, *exc):
        for path, kind in reversed(self.created):
            if not os.path.lexists(path):
                continue
            tag = getattr(os.lstat(path), 'st_reparse_tag', 0)
            if kind == 'junction':
                if tag == JUNCTION_TAG:
                    os.rmdir(path)  # removes only the junction, never its target
            elif tag == 0:
                try:
                    os.rmdir(path)
                except OSError:
                    pass


def sections(img):
    pe = struct.unpack_from('<I', img, 0x3C)[0]
    n = struct.unpack_from('<H', img, pe + 6)[0]
    first = pe + 24 + struct.unpack_from('<H', img, pe + 20)[0]
    return [struct.unpack_from('<IIII', img, first + 40 * i + 8) for i in range(n)]


def pe_checksum(data):
    """The checksum Windows computes for an image whose CheckSum field is zero."""
    total = 0
    padded = data + b'\0' * (len(data) & 1)
    for (word,) in struct.iter_unpack('<H', padded):
        total += word
        total = (total & 0xFFFF) + (total >> 16)
    total = (total & 0xFFFF) + (total >> 16)
    return (total + len(data)) & 0xFFFFFFFF


def stamp(image, values):
    """Writes the original link time stamps and CodeView GUID/age into the image's own header fields."""
    data = bytearray(image)
    pe = struct.unpack_from('<I', data, 0x3C)[0]
    data[pe + 8:pe + 12] = bytes.fromhex(values['coff_time_date_stamp'])
    secs = sections(data)

    def off(rva):
        for vsize, va, rsize, rptr in secs:
            if va <= rva < va + max(vsize, rsize):
                return rva - va + rptr
        return rva

    rva, size = struct.unpack_from('<II', data, pe + 24 + 96 + 6 * 8)
    stamps = values['debug_time_date_stamps']
    if size // 28 != len(stamps):
        fail('the image has %d debug directory entries, the original %d' % (size // 28, len(stamps)))
    for i, raw in enumerate(stamps):
        e = off(rva) + 28 * i
        data[e + 4:e + 8] = bytes.fromhex(raw)
        if struct.unpack_from('<I', data, e + 12)[0] == 2:
            p = struct.unpack_from('<I', data, e + 24)[0]
            if data[p:p + 4] != b'RSDS':
                fail('no CodeView RSDS record in the image')
            data[p + 4:p + 24] = bytes.fromhex(values['codeview_guid_age'])
    at = pe + 24 + 64
    data[at:at + 4] = b'\0\0\0\0'
    data[at:at + 4] = struct.pack('<I', pe_checksum(bytes(data)))
    return bytes(data)


def build_mss32_import_lib(vc, out, work, env_fn, spec):
    """Build mss32.lib from our own export list so VC8 lib.exe assigns hint 40 to _AIL_WAV_info@8."""
    w = work / 'mss32'
    w.mkdir(parents=True, exist_ok=True)
    c_lines = []
    for name in spec['exports']:
        m = re.match(r'^_([A-Za-z0-9_]+)@(\d+)$', name)
        if m:
            fn, nbytes = m.group(1), int(m.group(2))
            args = ', '.join('int a%d' % i for i in range(nbytes // 4)) or 'void'
            c_lines.append('__declspec(dllexport) int __stdcall %s(%s) { return 0; }' % (fn, args))
        else:
            c_lines.append('__declspec(dllexport) int __cdecl %s(void) { return 0; }' % name)
    stub_c = w / 'mss32_stub.c'
    stub_obj = w / 'mss32_stub.obj'
    defn = w / 'mss32.def'
    out_lib = out / 'obj' / 'mss32.lib'
    stub_c.write_text('\n'.join(c_lines) + '\n', encoding='ascii')
    defn.write_text('LIBRARY %s\n' % spec['dll'], encoding='ascii')
    env = env_fn(w)
    rc, text = run([vc / 'bin/cl.exe', '/nologo', '/c', '/TC', '/Fo' + str(stub_obj), str(stub_c)],
                   w, env, w / 'compile.log')
    if rc:
        fail('mss32 stub compile failed, see %s\n%s' % (w / 'compile.log', text[-2000:]))
    rc, text = run([vc / 'bin/lib.exe', '/NOLOGO', '/MACHINE:X86', '/DEF:' + str(defn),
                    '/OUT:' + str(out_lib), str(stub_obj)], w, env, w / 'lib.log')
    if rc:
        fail('mss32.lib creation failed, see %s\n%s' % (w / 'lib.log', text[-2000:]))
    return out_lib


def expand(text, values):
    for key, value in values.items():
        text = text.replace('{' + key + '}', value)
    return text


def main():
    env_or = lambda name, default: os.environ.get(name, default)
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--out', type=Path, required=True, help='output folder; must be empty or not exist')
    ap.add_argument('--vc', type=Path, default=env_or('LINKER_PC_VC', 'C:/Program Files/Microsoft Visual Studio 8/VC'),
                    help='VC folder of Visual C++ 2005 SP1 (bin, include, lib)')
    ap.add_argument('--sdk', type=Path, default=env_or('LINKER_PC_SDK', 'C:/Program Files/Microsoft Platform SDK'),
                    help='Windows Platform SDK 2003 R2 folder (Include, Lib, Bin/mt.exe)')
    ap.add_argument('--dxsdk', type=Path, default=env_or('LINKER_PC_DXSDK', 'C:/Program Files/Microsoft DirectX SDK (June 2007)'),
                    help='DirectX SDK (June 2007) folder (Include and Lib/x86/d3dx9.lib)')
    ap.add_argument('--no-verify', action='store_true', help='skip the check of the tool-chain files')
    ap.add_argument('--jobs', type=int, default=4, help='parallel compiles (default 4)')
    ap.add_argument('--identical', action='store_true',
                    help="compile via the original source path, write linker_pc_identical.exe with "
                         "the original link-time stamps, and compare with the original")
    args = ap.parse_args()

    manifest = json.loads((HERE / 'linker_pc.json').read_text(encoding='utf-8'))
    vc, sdk, dxsdk = (p.resolve() for p in (args.vc, args.sdk, args.dxsdk))
    ide = vc.parent / 'Common7/IDE'
    if not args.no_verify:
        tc = manifest['toolchain']
        verify(vc, tc['vc'], 'Visual C++ 2005 SP1')
        verify(ide, tc['ide'], 'Visual C++ IDE')
        verify(sdk, tc['sdk'], 'Platform SDK')
        verify(dxsdk, tc['dxsdk'], 'DirectX SDK')
        verify(vc / 'include', manifest['vc_headers'], 'Visual C++ headers')

    out = args.out.resolve()
    if out.exists() and any(out.iterdir()):
        fail('%s is not empty' % out)
    obj, work = out / 'obj', out / 'work'
    for folder in (obj, work):
        folder.mkdir(parents=True, exist_ok=True)

    def environment(folder):
        e = {k: v for k, v in os.environ.items() if k.upper() not in ('INCLUDE', 'LIB', 'CL', '_CL_', 'LINK', '_LINK_')}
        e['INCLUDE'] = os.pathsep.join([str(vc / 'include'), str(sdk / 'Include'), str(dxsdk / 'Include')])
        e['LIB'] = os.pathsep.join([str(vc / 'lib'), str(sdk / 'Lib'), str(dxsdk / 'Lib/x86')])
        e['PATH'] = os.pathsep.join([str(vc / 'bin'), str(ide), e.get('PATH', '')])
        e['TMP'] = e['TEMP'] = str(folder)
        return e

    units = manifest['units']
    started = time.monotonic()

    def compile_all(src_root, exact_paths):
        src_str = os.path.normpath(str(src_root))
        src_inc = src_str[0].lower() + src_str[1:] if (exact_paths and len(src_str) >= 2 and src_str[1] == ':') else src_str
        values = {'src': src_str, 'src_inc': src_inc}

        def compile_unit(unit):
            obj_path = obj / (unit['obj'] + '.obj')
            obj_path.parent.mkdir(parents=True, exist_ok=True)
            folder = work / unit['obj']
            folder.mkdir(parents=True, exist_ok=True)
            pdb_name = 'vc80.pdb' if unit.get('kind') == 'library' else 'compiler.pdb'
            command = [vc / 'bin/cl.exe', *unit['flags']]
            command += ['/I' + expand(i, values).replace('/', '\\') for i in unit.get('include', [])]
            if exact_paths or unit.get('kind') == 'library':
                src_arg = os.path.normpath(str(src_root / unit['source']))
            else:
                src_arg = expand(unit['file'], values)
            command += ['/Fo' + str(obj_path), '/Fd' + str(folder / pdb_name), src_arg]
            cwd = Path(os.path.normpath(str(src_root / unit['cwd'])))
            rc, text = run(command, cwd, environment(folder), folder / 'compile.log')
            return unit, rc, text

        with ThreadPoolExecutor(max(1, args.jobs)) as pool:
            results = list(pool.map(compile_unit, units))
        failed = [(u, text) for u, rc, text in results if rc]
        for u, text in failed:
            print('compile failed: %s\n%s' % (u['source'], text[-2000:]), file=sys.stderr)
        if failed:
            fail('%d of %d units did not compile' % (len(failed), len(units)))
        print('compiled %d units' % len(units), flush=True)

    if args.identical:
        with SourceAlias(manifest['source_alias'], ROOT / 'src') as alias_root:
            compile_all(alias_root, exact_paths=True)
    else:
        compile_all(ROOT / 'src', exact_paths=False)

    link_env = environment(work)
    mss32_lib = build_mss32_import_lib(vc, out, work, environment, manifest['mss32_import_lib'])

    libraries = []
    for lib in manifest['link']['libraries']:
        if lib == 'mss32.lib':
            libraries.append(str(mss32_lib))
            continue
        members = [u for u in units if u.get('library') == lib]
        if members:
            lib_path = obj / lib
            lib_rsp = out / (Path(lib).stem + '.rsp')
            lib_rsp.write_text('\n'.join('"%s"' % (obj / (u['obj'] + '.obj')) for u in members) + '\n', encoding='ascii')
            rc, text = run([vc / 'bin/lib.exe', '/NOLOGO', '/OUT:' + str(lib_path), '@' + str(lib_rsp)],
                           out, link_env, out / ('%s.log' % lib))
            if rc:
                fail('lib failed for %s, see %s\n%s' % (lib, out / ('%s.log' % lib), text[-3000:]))
            libraries.append(str(lib_path))
        else:
            libraries.append(lib.replace('{dxsdk}', str(dxsdk)))

    image = out / 'linker_pc_unstamped.exe'
    response = list(manifest['link']['flags'])
    response += ['/OUT:' + str(image), '/PDB:' + str(out / 'linker_pc.pdb'), '/MAP:' + str(out / 'linker_pc.map')]
    response += [str(obj / (u['obj'] + '.obj')) for u in units if not u.get('library')]
    response += libraries
    rsp = out / 'link.rsp'
    rsp.write_text('\n'.join('"%s"' % r if ' ' in r else r for r in response) + '\n', encoding='ascii')
    print('linking %d direct objects and %d archive members' % (
        sum(1 for u in units if not u.get('library')),
        sum(1 for u in units if u.get('library')),
    ), flush=True)
    rc, text = run([vc / 'bin/link.exe', '@' + str(rsp)], out, link_env, out / 'link.log')
    if rc:
        fail('link failed, see %s\n%s' % (out / 'link.log', text[-3000:]))
    rc, text = run([sdk / 'Bin/mt.exe', '-nologo', '-manifest', ROOT / manifest['link']['manifest'],
                    '-outputresource:%s;1' % image], out, link_env, out / 'manifest.log')
    if rc:
        fail('mt failed, see %s\n%s' % (out / 'manifest.log', text[-3000:]))

    final = out / 'linker_pc.exe'
    final.write_bytes(image.read_bytes())
    print('%s  %s  (%.0f s)' % (sha256(final), final, time.monotonic() - started))
    if not args.identical:
        print('built; run with --identical to build via %s with the original link-time stamps and compare with the original'
              % manifest['source_alias'])
        return 0
    stamped = out / 'linker_pc_identical.exe'
    stamped.write_bytes(stamp(image.read_bytes(), manifest['stamp']))
    digest = sha256(stamped)
    print('%s  %s' % (digest, stamped))
    if digest == manifest['original_sha256']:
        print('IDENTICAL to the original image')
        return 0
    print('DIFFERENT from the original image (expected %s)' % manifest['original_sha256'])
    return 1


if __name__ == '__main__':
    sys.exit(main())
