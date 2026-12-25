# linker_pc — Call of Duty 4: Modern Warfare Fastfile Linker (Byte-Identical Source)

Compiles with Visual C++ 2005 (8.0) to the exact bytes of the original `linker_pc.exe`, with the metadata stamp described below.

A source reconstruction of `linker_pc.exe`, the tool that links assets into fastfiles (it reads the zone source lists, loads the
converted materials, images, models, animations, effects, sounds, menus, weapons and the compiled map, and writes the compressed
`.ff` file) that shipped with the Call of Duty 4: Modern Warfare mod tools (linked 2008-01-09). The source is written so that
Microsoft Visual C++ 2005 reproduces the original machine code and layout.

This project is not affiliated with or endorsed by Activision, Infinity Ward, id Software, ZeniMax or Microsoft.
"Call of Duty" and "Quake" are trademarks of their respective owners and are used here only to describe what the code is.
No game data, no original binary and no Microsoft software is part of this repository.

## Status

- **266 of 266** translation units compile and link into the image: 96 of the program and 170 of the libraries it contains. Every
  function of the image is identical to the original in code, relocations and data.
- The program links normally. `--identical` writes a separate copy with the recorded link-time stamp fields (PE time stamp, debug
  directory time stamp, CodeView GUID and age, and the PE checksum computed from the result). That copy is **byte-identical** to the
  original: 1,163,264 bytes, SHA-256 `7a3bd700eb4e21f5dafd94b25f54600e6963c15d4cec2ddef76d3661ae524c31`. Code, data, imports, layout
  and the Rich header come from compilation and linking; the stamp changes only the metadata fields.
- Byte identity proves the compiled image, not the source text: where several spellings compile to the same bytes, the choice among
  them is not evidence about the original.
- The source also contains functions that the linker discards. They are reconstructions, not recovered code, and are marked as such.

Details: [docs/KNOWN_DIFFERENCES.md](docs/KNOWN_DIFFERENCES.md). The C/C++ runtime, zlib, minizip, LibTomCrypt, LibTomMath and the
Open Dynamics Engine are third-party code.

## Requirements

- Windows and Python 3.9 or later (standard library only).
- Visual C++ 2005 SP1: `cl.exe` 14.00.50727.762 and `link.exe` 8.00.50727.762, with its static runtime.
- Windows Server 2003 R2 Platform SDK (March 2006): headers, import libraries and `mt.exe`.
- DirectX SDK (June 2007): headers and `d3dx9.lib`.
- Every tool and library file the build uses is SHA-256 pinned in `build/linker_pc.json`; other versions are refused.
- The original image contains source paths below `C:\trees\cod3-pc\cod3-modtools\cod3src`. With `--identical` the build therefore
  creates a directory junction there for the length of the compilation and removes it afterwards. It refuses to run if
  `C:\trees\cod3-pc` already exists and points elsewhere. A build without `--identical` does not need the path.

## Build

```bat
python -I build\build.py --out <empty folder> --vc <VC folder> --sdk <Platform SDK folder> --dxsdk <DirectX SDK folder> --identical
```

The folders can also be given as the environment variables `LINKER_PC_VC`, `LINKER_PC_SDK` and `LINKER_PC_DXSDK`. The build runs from
any working directory and any location of the repository. It compiles the 266 units listed in `build/linker_pc.json` (about half a
minute), links them and embeds the manifest. With `--identical` it also writes `linker_pc_identical.exe`; the last line is
`IDENTICAL to the original image` when that file equals the original. It never runs the resulting program. The output folder also
receives the compiler and linker logs, the link map and the PDB.

## Binaries

This repository contains no executables. The program it rebuilds is the original `linker_pc.exe` from the Call of Duty 4 mod tools;
if you just need the tool, use the official mod tools.

## How the match is established

Each function is compiled with the original compiler and measured flags. Its instruction bytes, relocation targets, jump tables and
C++ exception-handling contributions must agree with the original. The complete linked image is then compared byte for byte,
including headers, data, imports and padding. The per-function checks used private tooling; the standalone build needs only the
source in `src/` and the manifest in `build/linker_pc.json`. Where several spellings give identical bytes, the choice among them is
not evidence about the original source.

## Repository layout

```
src/        the reconstruction (linker/ the program itself, common/ shared tool code, src/ engine code: database (asset writing and
            fastfile streams), gfx_d3d, xanim, EffectsCore, qcommon, universal, ui, game, bgame, stringed, script, physics, win32;
            src/zlib, src/minizip, src/physics/ode and libs/ third-party libraries and command line helpers)
build/      build.py, linker_pc.json (units, flags, link line, pinned tool chain, recorded stamp values)
docs/       known differences, evidence, inferred names
COPYING     GPLv3 with id Software's additional terms
THIRD_PARTY_NOTICES.md
```

## License

GPL-3.0-or-later with the additional terms id Software applied to its Wolfenstein source releases: see [COPYING](COPYING). Files that
carry id Software's original Quake III Arena header keep it (GPL version 2 or, at your option, any later version), which is used
here under version 3. Third-party code (zlib, minizip, LibTomCrypt, LibTomMath, Open Dynamics Engine) is under its own terms: see
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Credits

- Reconstruction by Jane.
- Published by Rose.

Evidence and sources (details in [EVIDENCE.md](docs/EVIDENCE.md) and [INFERRED_NAMES.md](docs/INFERRED_NAMES.md)):

- id Software: Quake III Arena and the Return to Castle Wolfenstein and Wolfenstein: Enemy Territory source releases, the base of
  the engine family.
- Jean-loup Gailly and Mark Adler (zlib 1.1.4), Gilles Vollant (minizip), Tom St Denis (LibTomCrypt and LibTomMath), Russell L.
  Smith (Open Dynamics Engine).
- Function and variable names come from strings in the binary, the published sources above and the symbol tables, link maps and
  debug information of other builds of the same game family, wherever the compiled image agrees; the rest are descriptive.

## Ports

This repository is the byte-identical reference build and stays that way. Ports to x64, to modern compilers or to other
platforms are welcome as forks; the hope is that someone takes this on.
