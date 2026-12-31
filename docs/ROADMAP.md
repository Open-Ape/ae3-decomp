# Roadmap

## Done

- **Matching.** Since December 2026 every function that was compiled from C or C++ has a matching source, in the
  NTSC-U, the PAL and the NTSC-J version. The way there is recorded in [history/progress.md](history/progress.md) and
  [decomp-milestones.md](decomp-milestones.md).
- **A strict check.** A match covers the whole function, every address in it and the data that belongs to it
  ([contributing/workflow.md](contributing/workflow.md)). When this comparison was introduced, a review of the whole
  tree found three functions that had been counted although a table or a string of theirs was wrong, one that had
  passed through a loophole, and 14 functions that had been listed as original assembly although they were compiled
  code. All of them match now. `python3 tools/progress.py --complete` fails if a function has no matching source.

- **Names.** Every function has a name (`config/symbol_addrs.txt`). Where it is ours, its reason stands beside it, so that
  others can check it. The classes of the game objects have the names that the game itself shows
  ([game/classes.md](game/classes.md)). Most of the other names are ours. They can be wrong, and a better one is always
  welcome.

## Next

The work goes on with the sources themselves. All functions keep matching while the sources change, and the check stays
as it is. The goals for this repository, in no fixed order except that the last one needs the fourth:

1. **Types.** The main work now. About half of the sources use the placeholders of the decompiler (`M2C_FIELD`, `temp_v0`), and
   most of the game's data is still named after its address (`D_XXXXXXXX`). The goal is real structs and names for
   variables, fields and arguments, each with a reason that others can check ([contributing/style.md](contributing/style.md)).
2. **Shared headers.** About 4,500 source files define the structs they use themselves, and the declarations of one
   function can differ from file to file. The goal is one declaration for each class and each function, in headers that
   all files include.
3. **Fewer matching devices.** Register pins, empty asm statements, volatile accesses and extra compiler options stand
   where no plain form is known that gives the retail instructions. The goal is plain code with the right types and
   statement order.
4. **Data.** The sources refer to the game's tables, strings and other data by address. The goal is definitions in the
   order of the original files, within the limits that [LEGAL.md](../LEGAL.md) sets.
5. **A linked executable.** So far the functions are compared one by one. The goal is to link the objects and the data
   into a file with the SHA-1 of the retail executable. That also checks what a comparison of single functions cannot
   show: the order of the files and the space between them.

Alongside, [game/README.md](game/README.md) describes how the game works, as far as it is understood.

## The PC port

The native PC port, [ae3-port](https://github.com/Open-Ape/ae3-port), is built from this project and can be played on
Windows: the decompiled code compiled as a normal PC program, the console's libraries replaced where the game calls
them, and a renderer of its own. No emulation.
OpenGOAL and OpenRAC brought their games to PC this way. [reape3](https://github.com/Open-Ape/reape3) served as a
research tool (traces, checks of how the real game behaves); the port does not build on it.

The port needs what the list above brings: readable code, real types and the data. Inline PS2 assembly in matched files
(VU0 and 128-bit helpers) gets plain C replacements on the port's side; the matching sources stay as they are.
