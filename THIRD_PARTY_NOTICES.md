# Third-party notices

The components below are included under their own terms. Original per-file copyright and licence notices are retained in the files.
Each library folder holds its licence and, as `STUDIO_DIFF.patch`, the differences from the published version that the original program
shows.

## id Software (Quake III Arena, Return to Castle Wolfenstein, Wolfenstein: Enemy Territory)

Much of the shared engine code and of the tool library descends from code published by id Software (for example
`src/common/bspfile.cpp`, `src/src/botlib/l_precomp.cpp`, `l_script.cpp`, `src/src/qcommon/md4.cpp`, `src/src/universal/com_files.cpp`,
`com_math.cpp`, `com_memory.cpp`, `dvar.cpp`, `q_parse.cpp`, `q_shared.cpp` and `src/libs/cmdlib`). Files that carry id Software's
header ("Copyright (C) 1999-2005 Id Software, Inc.", GNU GPL version 2 or, at your option, any later version) keep it; those headers
must not be removed. The files are adapted, not an original id Software or Infinity Ward source release.

## zlib 1.1.4 (`src/src/zlib`, headers also in `src/third_party/zlib-1.1.4`)

Copyright (C) 1995-2002 Jean-loup Gailly and Mark Adler. The licence is in `LICENSE` and in `zlib.h`:

> This software is provided 'as-is', without any express or implied warranty. In no event will the authors be held
> liable for any damages arising from the use of this software.
>
> Permission is granted to anyone to use this software for any purpose, including commercial applications, and to alter
> it and redistribute it freely, subject to the following restrictions:
>
> 1. The origin of this software must not be misrepresented; you must not claim that you wrote the original software.
>    If you use this software in a product, an acknowledgment in the product documentation would be appreciated but is not
>    required.
> 2. Altered source versions must be plainly marked as such, and must not be misrepresented as being the original software.
> 3. This notice may not be removed or altered from any source distribution.

This copy is altered from zlib 1.1.4 as the original program's build was: ANSI prototypes, engine allocation in `zutil.c` and
`deflateInit`, and an unrolled hash slide in `fill_window`. Only the ten units that the program uses are included.

## minizip / unzip 0.15 (`src/src/minizip`)

"unzip 0.15 Copyright 1998 Gilles Vollant". The code was published by id Software inside the Quake III Arena source release together
with the notice kept in `unzip.c` and `LICENSE.minizip`. The file access goes through the engine's file wrapper, and routines for the
archive cache were added.

## LibTomCrypt 1.17 and LibTomMath 0.41 (`src/libs/libtomcrypt-1.17`, `src/libs/libtommath-0.41`)

By Tom St Denis, released to the public domain. Only the units that the program uses are included. Changed: the feature selection in
`tomcrypt_custom.h`, `MAX_RSA_SIZE` 2048, one `#undef` in `rng_get_bytes.c`, and `MP_PREC` 64 in `tommath.h`.

## Open Dynamics Engine (`src/src/physics/ode`)

Copyright (C) 2001-2004 Russell L. Smith. The subset used here (`fastdot`, `fastlsolve`, `fastltsolve`, `mass`, `matrix` and their
headers) is available under the licences in `LICENSE.TXT` (GNU LGPL) and `LICENSE-BSD.TXT` (BSD style). Changed: single precision,
the engine's assertions, and mass and matrix routines for 3x3 tensors.

## Not included

No Microsoft software (compiler, linker, libraries, Platform SDK, DirectX SDK), no part of the Miles Sound System and no part of the
original `linker_pc.exe` is distributed here. `build/linker_pc.json` stores recorded constants of the original executable (its SHA-256,
link time stamps, PDB GUID and age) and a list of export names; they are data, not code. The tool chain and SDK files must be supplied
under their own licences.
