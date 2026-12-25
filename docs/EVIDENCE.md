# Evidence

The reconstruction is checked against one binary, the original `linker_pc.exe` (Call of Duty 4 mod tools, linked 2008-01-09,
1,163,264 bytes). Everything else below informed names, types, file organisation and code shape; none of it replaced the comparison
with the image.

## The original program

- Machine code, relocations, data, imports and the Rich header: the compiler (Visual C++ 2005 SP1), the linker version, the flags
  (`/O2`, `/MT`, `/GS`, linked with `/OPT:REF /OPT:ICF`) and the import libraries.
- Strings in the binary: assertion texts with expressions, source paths (`c:\trees\cod3-pc\cod3-modtools\cod3src\...`) and line
  numbers, console messages and option names. Assertion strings fix expression spelling and file names; their line numbers are
  reproduced with `#line` directives.
- The debug directory: the PDB path `C:\trees\cod3-pc\cod3-modtools\cod3src\linker\linker_pc\Release\linker_pc.pdb`.

## Published source

- id Software: Quake III Arena (`qcommon`, `botlib`, `q3map` common code) and the Return to Castle Wolfenstein and Wolfenstein: Enemy
  Territory source releases. The shared engine code and the tool library descend from them; where the binary agrees, their text is
  kept as published.
- zlib 1.1.4, minizip (unzip 0.15), LibTomCrypt 1.17, LibTomMath 0.41 and the Open Dynamics Engine.

## Other builds of the same code family

- The Call of Duty 4 Xbox 360 debug builds (2007), whose PDB files and link maps name the shared engine code, its types and
  members, and give the order of the object files.
- The Call of Duty: Black Ops dedicated server symbol files, which name later versions of the same shared files.
- The other Call of Duty 4 mod tools and the World at War version of this program.
