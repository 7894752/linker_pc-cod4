# Known differences and limits

The stamped image has **zero differing, added or missing bytes** compared with the original `linker_pc.exe` from the Call of Duty 4
mod tools: **1,163,264 bytes**, SHA-256 `7a3bd700eb4e21f5dafd94b25f54600e6963c15d4cec2ddef76d3661ae524c31`.

## Metadata that changes with each link

A fresh link writes a new time stamp and CodeView identity. With `--identical`, `build/build.py` sets these fields in a separate copy
to the values of the original image, which are recorded in `build/linker_pc.json`, and recomputes the PE checksum over the result:

| Field | Original value |
| --- | --- |
| COFF time stamp and debug directory time stamp | `0x4784814F` (2008-01-09 08:09:51 UTC) |
| CodeView (RSDS) GUID | `30857e95-bb90-43fc-962a-c96911721246` |
| PDB age | 4 |
| PE checksum | `0x00120A70`, computed over the stamped image |

The original PDB path is given to the linker (`/PDBALTPATH`). Headers, sections, instructions, constants, initialised data, imports,
padding and the Rich header otherwise come from ordinary compilation and linking; the build never patches code or data.

## Source paths

Assertions store the path of their source file. The original was compiled below `C:\trees\cod3-pc\cod3-modtools\cod3src`, so a
byte-identical image can only be made with the source at that place; `--identical` uses a temporary directory junction for it. Without
`--identical` the paths are relative and the read-only data section is one page (4,096 bytes) smaller.

## Functions that the linker discards

The original was linked with `/OPT:REF` and `/OPT:ICF`: unused functions are removed, and functions with equal code are merged into
one. Which of several equal functions survives also depends on the functions that were removed. The original program had such unused
functions, but nothing of them is left in the image. The source therefore contains plausible ones, in the style of the file they stand
in, chosen so that the linker makes the same choices as in the original. They are not recovered code. Each is marked
`Dead-code reconstruction (not original source)`; none of them contributes a byte to the image.

The order of a few unused functions and of the explicit template instantiations in `src/src/database/db_assetnames.cpp` was chosen for the
same reason.

## What is a choice

- Names without a surviving witness are descriptive: see [INFERRED_NAMES.md](INFERRED_NAMES.md).
- Where several spellings compile to identical bytes, the spelling in the source is one of them; it is not a claim about the
  original text.
- `LocalConvertQuatToMat` and `LocalMatrixTransformVectorQuatTrans` (`src/src/xanim/xanim_public.h`) are `__forceinline`: they are inlined
  in the image, and Visual C++ 2005 does not inline them with plain `__inline`.
- Inline assembly is used only where the original has it: the fast memory routines and `BoxOnPlaneSide` published with Quake III Arena,
  the x87 rounding and sine/cosine helpers, the stack walk of the assertion handler and a leading-zero count.
- `mss32.lib`: the program imports one function from the Miles Sound System. The build makes its own import library from a list of
  export names; no file of that product is needed or included.
