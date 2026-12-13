# Roadmap

The [NTSC-U decompilation milestones](decomp-milestones.md) track matched functions and retail code bytes through 100%, with the current backlog and verification criteria.

ae3-decomp is the base for a native PC port of Ape Escape 3, built the way OpenGOAL and OpenRAC brought their games
to PC: the decompiled code compiled as a normal PC program, the console's libraries replaced where the game calls
them, and a renderer of its own. No emulation. [reape3](https://github.com/Open-Ape/reape3) is used as a research
tool (traces, checking how the real game behaves); the port does not build on it.

## What the port needs from the decompilation

Every function the game can run must be decompiled. Two kinds of decompiled code are kept apart:

- **matched:** rebuilds the original bytes exactly; this is what progress counts.
- **functional:** behaves the same but is not byte-exact yet. It lets the port run before everything matches, is
  listed separately, and is matched later. It never counts as matched.

Code that is only assembly so far cannot be used by a PC build. Inline PS2 assembly inside matched files (VU0 and
128-bit helpers) gets plain C replacements on the port's side; the matching sources stay as they are.

## Order of work

`tools/reachability.py` lists what the game can reach that has no C yet, nearest to the entry point first.

1. The boot and main-loop chain: functions reached by direct calls from the entry point.
2. The C++ systems the game creates first, reached through vtables.
3. The rest of the reachable code, largest first. Code nothing reaches comes last.

## Milestones

1. Boot chain fully decompiled (matched or functional).
2. Platform inventory: every call into the Sony libraries (disc, memory card, pads, sound, GS sync), the list of what
   the port replaces.
3. First host build: a slice of the decompiled code compiled for PC and run with test inputs.
4. The game boots natively with a placeholder renderer.
5. Native renderer: the game's frames drawn on the GPU; widescreen and higher resolutions follow.

## Alongside

- Renderer research: how the game builds a frame (DMA chains, VU1 programs), written up in docs/game/.
- Naming and documenting systems as they are understood (docs/game/).
