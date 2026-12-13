# NTSC-U decompilation milestones

At the December 12, 2026 checkpoint, the project counts **18,831 of 27,121 functions (69.43%)** and **1,854,688 of 5,399,204 retail code bytes (34.35%)**. That leaves 8,290 functions and 3,544,516 bytes, of which 181 functions (7,196 bytes) were assembly in the original program and are listed in `config/original_asm.txt`. Sources that depended on compiler settings or inline assembly still under review were withdrawn from the tree at this checkpoint, so some totals quoted in the entries below are higher. Percentages use the current split of `SCUS_975.01`. If better evidence changes a function boundary, record the denominator change separately from new matches.

## Targets

Checkpoint 2 targets full coverage of the US split. Steps 2a through 2d track progress toward it. Each row requires both minimums. The counts are rounded up to the next whole function or byte. These are working targets, with no calendar deadlines.

| Checkpoint | Function minimum | Code-byte minimum | Work to prioritize |
|---|---:|---:|---|
| 1 | 61% · 16,544 | 30% · 1,619,762 | Close near matches and reconstruct switch-heavy functions with their retail tables. |
| 2a | 70% · 18,985 | 50% · 2,699,602 | Group large functions by shared callees, argument types and data layouts. Verify a representative before applying the same definitions to its siblings. |
| 2b | 85% · 23,053 | 75% · 4,049,403 | Work through the remaining large routines. Revisit EE-specific vector operations, stack layouts and C++ compiler-generated functions by family. |
| 2c | 95% · 25,765 | 90% · 4,859,284 | Use the size-ranked backlog alongside a list of short unmatched functions. Audit functions skipped by drafting or compilation. |
| 2d | 99% · 26,850 | 99% · 5,345,212 | Give each remaining address a source owner or a concrete blocker. Recheck ambiguous boundaries, relocation targets and compiler settings. |
| 2 | 100% · 27,121 | 100% · 5,399,204 | Reproduce both totals from a fresh split and full EE build, and resolve every relocated field in each counted function. |

## Choosing the next large batch

Run `python tools/rank_families.py --sequence 6` to find groups of unmatched functions with six direct calls in the same order. The matched examples column lists verified routines that can supply types and helper functions, even when they are smaller than the minimum candidate size. For example, the sequence beginning with `00497C90 00125F60 00497C90 00125E90` occurs in three verified routines in `src/m2c/0011/cinema_text.c`. The scan follows instruction order and stops a sequence at indirect, unknown or recursive calls. Each unmatched caller counts once across the output. The bytes shown are whole caller sizes and give no guarantee of matching. Check each candidate with the retail compiler before adding it to a checkpoint.

Run `python tools/rank_families.py` after rebuilding the match ledger. It ranks groups of unmatched functions of at least 1,024 bytes that call the same pair of helpers. The ten groups have distinct callers. Their byte totals measure the code available to investigate.

The first group contains 39 switch-table callers of `0x0025B284` and `0x0025B2AC`, totaling 144,152 bytes. Start with `0x00555C44`: the current draft reproduces its entry frame and switch bounds. At `-Os -G0` it is 44 bytes short, and the retail body has more branch-likely instructions. Check the control flow and delay slots of a single case, then try that correction in a second caller before extending it across the group. The draft at `0x00232094` is also 44 bytes short, but it allocates an 80-byte stack frame where retail allocates 112.

The ten disjoint groups cover 460,248 retail bytes. In the largest group, 31 of 39 callers (119,420 bytes) also call `0x0026CCF0`. The callee reads the incoming single-precision argument in `$f12`. Adding that prototype to existing drafts restored the missing floating-point argument setup in `0x00555C44` and `0x005546D4`. Their compiled lengths stayed at 996/1,040 and 1,112/1,320 bytes respectively. Two control callers already passed a float and showed no improvement. Carry the verified argument type into future drafts and investigate the remaining control-flow differences separately.

In `0x00555C44`, all seven calls to the status helper `0x0025B980` lead to the same exit when it returns nonzero. Computing `object + 0x290` at the common final call restores the exact delay-slot instruction (`addiu a0,s1,0x290`) at all seven sites. Three of seven also have the retail branch opcode. The resulting 976-byte draft still differs from the 1,040-byte retail body. Rebuilding with typed primary-object fields at 11 offsets in `0x00555C44` and 14 in `0x005546D4` produced identical instruction bytes, so the next experiment targets control flow in the 976/1,040-byte and 1,112/1,320-byte drafts.

In `0x004DEBC4`, four local pointer tables (4, 4, 2 and 3 entries) start at stack offsets `0x00`, `0x10`, `0x20` and `0x30`. The two calls to `0x00275688` pass seven arguments, including two vectors by value. Restoring those arguments, the 32-byte temporary records and the 64-byte matrix output from `0x00277E6C` reproduces the 416-byte frame, the object in `s7` and both `bnezl` exits with `addiu a0,s7,0x238` in the delay slot. The current draft also reproduces the two VU unit-Z constructions and the packed four-byte copy from stack offset `0xA0` to object offset `0x7D0`. With the recovered float call signatures it compiles to 3,236 of 3,368 bytes at `-Os -G0 -mvu0-use-vf1-vf31`. Both prologues save three quadwords at stack offsets 0x130, 0x140 and 0x150. Retail uses `s0/s1/s2` and the draft uses `s0/s5/s6`. Explicitly reusing the packed (8, 0) pair across the first loop and fade call produced identical object code. Compare the other values kept live across calls in that loop before changing the remaining vector expressions.

Use `python tools/rank_families.py --identical --min-bytes 64` for a second queue. At the 18,388-function checkpoint, 238 groups of unmatched functions contain 498 addresses and 111,748 bytes with byte-identical bodies within each group. The three largest pairs start at `0x00380110`, `0x00263EF0` and `0x00311464`. All six functions now match, accounting for 12,064 bytes. Each address and its relocation targets were verified independently. The next cinema pair starts at `0x00151700` and `0x00151B38`. A draft of the first constructor reproduces its 160-byte stack frame and emits all eleven `ppacw` operations. The fifth argument to `0x0038B5C0` points to a 32-byte stack copy. The 1,076-byte draft still differs from the 1,080-byte retail body in the ten-icon loop.

All three representatives use the four-instruction packed equality idiom from `include/mmi.h`. The opt-in `--packed-names` mode of `tools/m2c_batch.py` recovered 22, 20 and 18 such comparisons in the three drafts. For the pair at `0x00311464` and `0x00311B8C`, the recovered constructor tests nine packed names and collects nonempty entries in a local array of nine 28-byte records. It then builds a heap array of the required length. The complete constructor is called after an eight-byte allocation at `0x0030F82C`. Reserving `a1` for arguments reproduces the final packed-name test, and `-fforce-addr` reproduces the indexed record copies. Across the 64 shortest unmatched functions containing the idiom, seven drafts compiled to retail length with resolved relocations, and none passed the full comparison. In `0x002216C0` the generated instructions reproduce all four instructions of the second comparison. The first comparison and the result use different registers.

The full packed-name sweep drafted 624 unmatched functions. Of these, 191 compiled in the initial pass. The 214 candidates with a literal zero register were then redrafted using `EQ128_ZERO`. One of those matched directly at `0x001E3EC4`. At `0x004C3060` a typed C++ comparison with `-fno-schedule-insns` restored both initial quadword loads and the branch delay slots.

At the 18,413-function checkpoint, 213 older failed drafts calling `0x0035AB88` represented 275,060 retail bytes. In 39 drafts, a pilot combined nonoverlapping `s128` stack slots into a 32-byte record where the retail code directly compared the high half. Three drafts then compiled, covering 1,276 retail bytes. None matched. In 26 of the other 36 drafts the first compiler error was still an undeclared stack pointer. Recover the individual stack buffers and outgoing arguments from retail before scaling up.

Run `python tools/rank_families.py --similar --min-bytes 128` to find instruction patterns for which `shape_transfer.py` still needs its first verified source. At 18,429 matches, 184 groups cover 422 addresses and 149,488 bytes. Groups with identical bytes throughout are excluded. The union with the 64-byte minimum identical-body queue covers 888 addresses and 245,516 bytes after removing ten overlapping addresses. These figures measure candidates only.

The largest pair, `0x00160B2C` and `0x0016142C`, contains 576 instructions each. Only eleven `addiu` operands differ. They select adjacent 44-byte blocks starting at `0x006CD928` and `0x006CD954`. Recover the first routine's 832-byte frame, then check both copies independently with their own data references.

## Second checkpoint progress

Checkpoint 2 requires **3,472,088 more matched bytes** and **7,803 more matched functions** to reach 100% on both measures.

The two-argument FILE3 command added 224 bytes. All 6 relocated fields resolved. Rebuilding 13,556 sources preserved all 19,317 prior matches.

FILE3 command packets and transfer wrappers added 1,440 bytes. All 33 relocated fields resolved. Rebuilding 13,556 sources preserved all 19,310 prior matches.

File request ring, file wrappers, group timing and object initialization added 1,344 bytes. All 94 relocated fields resolved. Rebuilding 13,555 sources preserved all 19,299 prior matches.

Menu group cleanup and linked object registration added 1,360 bytes. All 102 relocated fields resolved. Rebuilding 13,551 sources preserved all 19,294 prior matches.

Component updates, box radius test and insertion sort added 540 bytes. All 9 relocated fields resolved. Rebuilding 13,549 sources preserved all 19,291 prior matches.

Entry lookup, actor task, item construction and integer search added 844 bytes. All 20 relocated fields resolved. Rebuilding 13,546 sources preserved all 19,287 prior matches.

Default key setup and node registration added 1,048 bytes. All 23 relocated fields resolved. Rebuilding 13,542 sources preserved all 19,284 prior matches.

Cinema request and clock callbacks added 1,448 bytes. All 184 relocated fields resolved. Rebuilding 13,541 sources preserved all 19,282 prior matches.

Menu initialization, action tasks, filtered indices and resource handlers added 2,264 bytes. All 100 relocated fields resolved. Rebuilding 13,540 sources preserved all 19,274 prior matches.

Name entry initialization and dispatch added 276 bytes. All 2 relocated fields resolved. Rebuilding 13,534 sources preserved all 19,272 prior matches.

The name lookup and frame range blend added 396 bytes. All 29 relocated fields resolved. Rebuilding 13,532 sources preserved all 19,270 prior matches.

Two group end times and an action state task added 712 bytes. All 47 relocated fields resolved. Rebuilding 13,530 sources preserved all 19,267 prior matches.

Three action task constructors added 724 bytes. All 28 relocated fields resolved. Rebuilding 13,528 sources preserved all 19,264 prior matches.

Three vector component setters added 504 bytes. All 12 relocated fields resolved. Rebuilding 13,526 sources preserved all 19,261 prior matches.

Indexed handles and wildcard group actions added 2,576 bytes. All 63 relocated fields resolved. Rebuilding 13,525 sources preserved all 19,248 prior matches.

The timed cinema callback at 0x0013AEB0 added 412 bytes. All 51 relocated fields resolved. Rebuilding 13,523 sources preserved all 19,247 prior matches.

nine cinema phase and camera callbacks added 2,820 bytes. All 307 relocated fields resolved. Rebuilding 13,522 sources preserved all 19,238 prior matches.

five actor task parameter and transition checks added 1,144 bytes. All 38 relocated fields resolved. Rebuilding 13,519 sources preserved all 19,233 prior matches.

paired actor task availability checks added 536 bytes. All 20 relocated fields resolved. Rebuilding 13,517 sources preserved all 19,231 prior matches.

actor task constructors, links, position targets and flag resets added 2,144 bytes. All 74 relocated fields resolved. Rebuilding 13,515 sources preserved all 19,221 prior matches.

ten actor task setup and transition functions added 1,980 bytes. All 62 relocated fields resolved. Rebuilding 13,510 sources preserved all 19,211 prior matches.

four actor task transitions with VU0 position deltas added 940 bytes. All 28 relocated fields resolved. Rebuilding 13,505 sources preserved all 19,207 prior matches.

three action target updates and SG2 channel dispatch added 1,036 bytes. All 38 relocated fields resolved. Rebuilding 13,504 sources preserved all 19,203 prior matches.

The timed actor VU0 offset update added 460 bytes. All 23 relocated fields resolved. Rebuilding 13,502 sources preserved all 19,202 prior matches.

Six VU0 actor transforms and SG2 channel dispatch added 2,960 bytes. All 123 relocated fields resolved. Rebuilding 13,501 sources preserved all 19,195 prior matches.

Four timed actor states and SG2 command dispatch added 1,988 bytes. All 115 relocated fields resolved. Rebuilding 13,499 sources preserved all 19,190 prior matches.

Six named event handlers and two SG2 channel events added 3,880 bytes. All 168 relocated fields resolved. Rebuilding 13,497 sources preserved all 19,182 prior matches.

Five menu entry initializers and SG2 channel status added 3,720 bytes. All 258 relocated fields resolved. Rebuilding 13,495 sources preserved all 19,176 prior matches.

SG2 channel mode and voice masks added 616 bytes. All 28 relocated fields resolved. Rebuilding 13,493 sources preserved all 19,173 prior matches.

SG2 channel parameters, program selection and bend handlers added 1,880 bytes. All 103 relocated fields resolved. Rebuilding 13,492 sources preserved all 19,156 prior matches.

Indexed manager calls, name key checks and SG2 channel controls added 1,468 bytes. All 70 relocated fields resolved. Rebuilding 13,489 sources preserved all 19,142 prior matches.

Paired static vectors added 152 bytes. All 8 relocated fields resolved. Rebuilding 13,486 sources preserved all 19,140 prior matches.

Paired name lookups, setters and a static entry added 544 bytes. All 18 relocated fields resolved. Rebuilding 13,485 sources preserved all 19,135 prior matches.

Name pair initialization, group selection and object cleanup added 2,324 bytes. All 258 relocated fields resolved. Rebuilding 13,482 sources preserved all 19,130 prior matches.

Paired name tables and static keys added 3,400 bytes. All 449 relocated fields resolved. Rebuilding 13,477 sources preserved all 19,122 prior matches.

Static initialization, vector lifetimes and name tables added 1,316 bytes. All 99 relocated fields resolved. Rebuilding 13,472 sources preserved all 19,105 prior matches.

Four-part HUD display initializers added 680 bytes. All 64 relocated fields resolved. Rebuilding 13,468 sources preserved all 19,103 prior matches.

The chip counter initializers added 848 bytes. All 74 relocated fields resolved. Rebuilding 13,467 sources preserved all 19,101 prior matches.

Buffer unregistration and list owner deletion added 380 bytes. All 25 relocated fields resolved. Rebuilding 13,466 sources preserved all 19,097 prior matches.

Child array and group cleanup routines added 1,664 bytes. All 92 relocated fields resolved. Rebuilding 13,464 sources preserved all 19,091 prior matches.

Scene array teardown and deletion added 1,768 bytes. All 112 relocated fields resolved. Rebuilding 13,462 sources preserved all 19,088 prior matches.

Ape Throw team and record serialization added 752 bytes. All 43 relocated fields resolved. Rebuilding 13,461 sources preserved all 19,085 prior matches.

Gallery and scene entry destructors added 1,548 bytes. All 110 relocated fields resolved. Rebuilding 13,460 sources preserved all 19,079 prior matches.

Five groups of object destructors added 2,784 bytes. All 152 relocated fields resolved. Rebuilding 13,458 sources preserved all 19,064 prior matches.

The linked object deleting destructor added 372 bytes. All 12 relocated fields resolved. Rebuilding 13,453 sources preserved all 19,063 prior matches.

The paired list detach routines added 736 bytes. All 22 relocated fields resolved. Rebuilding 13,453 sources preserved all 19,061 prior matches.

Both packed matrix formatters added 1,024 bytes. All 38 relocated fields resolved. Rebuilding 13,452 sources preserved all 19,059 prior matches.

Player status helpers added 152 bytes. All 2 relocated fields resolved. Rebuilding 13,451 sources preserved all 19,055 prior matches.

Play-status backup and restore, indexed keys and entry visitors added 1,008 bytes. All 72 relocated fields resolved. Rebuilding 13,450 sources preserved all 19,048 prior matches.

Four key setup constructors added 1,048 bytes. All 18 relocated fields resolved. Rebuilding 13,447 sources preserved all 19,044 prior matches.

Context configuration and key setup added 268 bytes. All 7 relocated fields resolved. Rebuilding 13,446 sources preserved all 19,043 prior matches.

Language selection, four state reset routines and two reaction record functions added 984 bytes. All 44 relocated fields resolved. Rebuilding 13,446 sources preserved all 19,036 prior matches.

Two reaction table lookups and three attribute handlers added 956 bytes. All 65 relocated fields resolved. Rebuilding 13,444 sources preserved all 19,031 prior matches.

Two table constructors and a guarded record list copy added 984 bytes. All 75 relocated fields resolved. Rebuilding 13,444 sources preserved all 19,028 prior matches.

Both copies of the Lua script global initializer added 1,304 bytes. All 174 relocated fields resolved. Rebuilding 13,442 sources preserved all 19,026 prior matches.

Three point distance functions and a ray box rejection test added 804 bytes. All 21 relocated fields resolved. Rebuilding 13,441 sources preserved all 19,022 prior matches.

Seven ray and box intersection queries added 788 bytes. All 18 relocated fields resolved. Rebuilding 13,440 sources preserved all 19,015 prior matches.

Seven sphere intersection and cylinder query functions added 804 bytes. All 14 relocated fields resolved. Rebuilding 13,439 sources preserved all 19,008 prior matches.

Sixteen C sphere queries and four box helpers using inline VU0 assembly added 1,612 bytes. All 16 relocated fields resolved. Rebuilding 13,438 sources preserved all 18,988 prior matches.

The oriented box overlap test using inline VU0 assembly added 680 bytes with no relocations. Rebuilding 13,437 sources preserved all 18,987 prior matches.

The collision dispatch, table, coordinate and vector helpers added 1,344 bytes. All 65 relocated fields resolved. Rebuilding 13,436 sources preserved all 18,942 prior matches.

The 31 shared pointer, state and point operations added 988 bytes. All 12 relocated fields resolved. Rebuilding 13,419 sources preserved all 18,911 prior matches.

Three triangle intersection callbacks for lines, rays and segments added 528 bytes. All 3 relocated fields resolved. Rebuilding 13,414 sources preserved all 18,908 prior matches.

The VU0 library batch of 41 entry points using inline assembly and three C axis rotations added 1,620 bytes. All 18 relocated fields resolved. Rebuilding 13,413 sources preserved all 18,864 prior matches.

The shared VU0 dot product added 36 bytes. All 0 relocated fields resolved. Rebuilding 13,410 sources preserved all 18,863 prior matches.

The pointer-based VU0 plane constructor added 116 bytes. All 0 relocated fields resolved. Rebuilding 13,409 sources preserved all 18,862 prior matches.

Two VU0 plane constructors added 216 bytes. All 0 relocated fields resolved. Rebuilding 13,409 sources preserved all 18,860 prior matches.

Two packed state initializers added 296 bytes. All 4 relocated fields resolved. Rebuilding 13,408 sources preserved all 18,858 prior matches.

Two bitmask builders and two texture packet builders added 352 bytes. All 0 relocated fields resolved. Rebuilding 13,407 sources preserved all 18,854 prior matches.

Three copies of the in-place token parser added 480 bytes. All 0 relocated fields resolved. Rebuilding 13,405 sources preserved all 18,851 prior matches.

The studio set registration handler added 600 bytes. All 75 relocated fields resolved. Rebuilding 13,404 sources preserved all 18,850 prior matches.

The studio set restoration callback added 308 bytes. All 35 relocated fields resolved. Rebuilding 13,404 sources preserved all 18,849 prior matches.

Studio camera transitions added 1,336 bytes. All 188 relocated fields resolved. Rebuilding 13,404 sources preserved all 18,847 prior matches.

Four static initializers added 472 bytes. All 30 relocated fields resolved. Rebuilding 13,403 sources preserved all 18,843 prior matches.

Studio music and set selection handlers added 1,916 bytes. All 239 relocated fields resolved. Rebuilding 13,401 sources preserved all 18,840 prior matches.

Three cinema cast and menu routines added 800 bytes. All 75 relocated fields resolved. Rebuilding 13,401 sources preserved all 18,837 prior matches.

Janet and lane camera setup added 1,284 bytes. All 126 relocated fields resolved. Rebuilding 13,401 sources preserved all 18,835 prior matches.

Duel and return camera setup added 316 bytes. All 29 relocated fields resolved. Rebuilding 13,401 sources preserved all 18,834 prior matches.

Two boss camera setup routines added 824 bytes. All 76 relocated fields resolved. Rebuilding 13,401 sources preserved all 18,832 prior matches.

Two boss manager factories added 464 bytes. All 51 relocated fields resolved. Rebuilding 13,400 sources preserved all 18,830 prior matches.

Boss manager constructors added 240 bytes. All 20 relocated fields resolved. Rebuilding 13,400 sources preserved all 18,828 prior matches.

Monkey Book text and database loaders added 696 bytes. All 64 relocated fields resolved. Rebuilding 13,399 sources preserved all 18,826 prior matches.

Cinema cast manager and track initialization added 244 bytes. All 14 relocated fields resolved. Rebuilding 13,398 sources preserved all 18,825 prior matches.

Cinema music selection and handle replacement added 492 bytes. All 56 relocated fields resolved. Rebuilding 13,398 sources preserved all 18,824 prior matches.

Cinema caption copy and state accessors added 172 bytes. All 5 relocated fields resolved. Rebuilding 13,397 sources preserved all 18,821 prior matches.

Cinema camera sampling and cast frame playback added 616 bytes. All 15 relocated fields resolved. Rebuilding 13,395 sources preserved all 18,816 prior matches.

Cinema studio setup and voice cue access added 400 bytes. All 28 relocated fields resolved. Rebuilding 13,394 sources preserved all 18,813 prior matches.

Cinema cast teardown and entry scan added 400 bytes. All 8 relocated fields resolved. Rebuilding 13,393 sources preserved all 18,810 prior matches.

Cinema cast slots and camera track access added 236 bytes. All 4 relocated fields resolved. Rebuilding 13,393 sources preserved all 18,806 prior matches.

Cinema cast preparation and playback clock added 752 bytes. All 63 relocated fields resolved. Rebuilding 13,392 sources preserved all 18,804 prior matches.

Cinema catalog record creation and cast updates added 812 bytes. All 26 relocated fields resolved. Rebuilding 13,391 sources preserved all 18,802 prior matches.

Cinema title lookup and registration added 344 bytes. All 15 relocated fields resolved. Rebuilding 13,391 sources preserved all 18,800 prior matches.

Cinema cast initialization and directional repeat counters added 872 bytes. All 66 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,796 prior matches.

Cinema toggle and list selection callbacks added 288 bytes. All 15 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,794 prior matches.

Cinema record refresh and phase transition added 472 bytes. All 57 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,793 prior matches.

Cinema mode routing and menu switch tables added 2,324 bytes. All 315 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,791 prior matches.

Cinema sound exit and three cinema initialization callbacks added 2,036 bytes. All 247 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,787 prior matches.

Cinema playback callbacks and menu transitions added 1,364 bytes. All 146 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,784 prior matches.

Cinema save routing and playback transitions added 2,592 bytes. All 299 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,780 prior matches.

Four cinema save menu and request callbacks added 3,388 bytes. All 417 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,776 prior matches.

Cinema record writer added 1,048 bytes. All 121 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,775 prior matches.

Seven cinema save callbacks added 5,900 bytes. All 730 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,768 prior matches.

Cinema save prompt timeout added 632 bytes. All 73 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,767 prior matches.

Four cinema and menu callbacks added 1,416 bytes. All 157 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,763 prior matches.

Two cinema transitions added 1,060 bytes. All 131 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,761 prior matches.

Fourteen more scene destructor entries across five groups added 4,288 bytes. All 261 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,747 prior matches.

Eighteen destructor entries across six groups added 6,316 bytes. All 324 relocated fields resolved. Rebuilding 13,390 sources preserved all 18,729 prior matches.

Six constructors, two bitfield updates, two matrix copies and a GIF packet writer added 828 bytes. All 15 relocated fields resolved. Rebuilding 13,387 sources preserved all 18,718 prior matches.

Four by-value list dispatchers, ten actor updates and six registry routines added 3,484 bytes. All 158 relocated fields resolved. Two full rebuilds of 13,383 sources preserved all 18,698 prior matches and all first-batch additions.

Fifteen range, registry and array cleanup routines added 1,488 bytes. All 69 relocated fields resolved. Rebuilding 13,380 sources preserved all 18,683 previous matches.

The deleting destructor at `00444444` added 508 bytes with all 51 relocated fields resolved. It shares its cleanup code with `00444234`. Rebuilding 13,377 sources preserved all 18,682 previous matches.

Five virtual dispatch wrappers, two range-count helpers and a destructor added 540 bytes. All 12 relocated fields resolved. Rebuilding 13,377 sources preserved all 18,674 previous matches.

Fourteen cinema setup, text and transition handlers added 4,244 bytes. All 439 relocated fields resolved. Rebuilding 13,375 sources preserved all 18,660 previous matches.

Nine deleting destructors added 1,420 bytes with all 99 relocated fields resolved. Their folder disables sibling-call optimization to preserve the final delete calls. Rebuilding 13,375 sources preserved all 18,651 previous matches.

Another 22 non-deleting destructor entry points added 2,700 bytes. All 194 relocated fields resolved. Rebuilding 13,375 sources preserved all 18,629 previous matches.

Pairing 91 destructors with their deleting variants and matching one string conversion added 11,936 bytes. All 1,009 relocated fields resolved. Rebuilding 13,375 sources preserved all 18,537 previous matches.

Four cinema choice handlers and one menu entry update added 5,556 bytes. A full rebuild of 13,374 sources preserved all 18,532 prior matches. All 652 relocated fields in the new routines resolved.

Twelve cinema callback setup and transition routines added 4,204 bytes. All 430 relocated fields resolved. Rebuilding 13,374 sources preserved all 18,520 previous matches.

Three cinema callbacks added 1,428 bytes. Each waits for the same readiness flag before installing a different handler. All 171 relocated fields resolved. Rebuilding 13,374 sources preserved all 18,517 previous matches.

Eleven cinema text handlers added 6,432 bytes. Eight close the text and three switch to another callback. All 749 relocated fields resolved. Rebuilding 13,374 sources preserved all 18,506 previous matches.

Ten menu cleanup routines added 1,732 bytes in a separate build of the new source. They walk 84-byte table entries and reload the object pointer after the first cleanup call. All 132 relocated fields resolved. The previous 18,496 matches are unchanged.

Four state selectors and seven virtual call wrappers added 1,956 bytes. The selectors dispatch through the same handler slot and initialize a separate state for each of four cases. All 160 relocated fields resolved. Rebuilding 13,372 sources preserved all 18,485 previous matches.

Five signed angle calculations added 1,908 bytes. Four adjust the input angles before subtraction. The fifth adjusts the difference, preserving the original order of floating-point operations. All 114 relocated fields resolved. Rebuilding 13,369 sources preserved all 18,474 previous matches. A separate build of the new C++ source verified six more functions (672 bytes). Each walks the same list and calls a different virtual method on every item.

Twelve menu operations share a 24-byte sprite slot. Matching them recovered 600 bytes with five resolved calls. Rebuilding 13,369 sources preserved all 18,462 previous matches.

Three additional VU0 dispatch routines use the same two vectors at offsets 0x1B70, 0x780 and 0x770. This recovered 408 bytes with 12 resolved relocations. Rebuilding 13,368 sources preserved all 18,459 previous matches.

Six dispatch routines build a downward vector with VU0 and pass it to `0x002540E4`. They recovered 816 bytes with 24 resolved relocations. Rebuilding 13,368 sources preserved all 18,453 previous matches.

Four selection routines advance the highlighted track and reset the other track. This recovered 944 bytes and resolved 16 calls. Rebuilding 13,367 sources preserved all 18,449 previous matches.

Four menu routines advance two pairs of tracks, clamping each frame at five. Together they recovered 912 bytes with 16 resolved calls. Rebuilding 13,367 sources preserved all 18,445 previous matches.

The four matrix wrappers at `0x004B7A84` through `0x004B7B44` take a matrix by value and forward its address to `0x001AF964`. This recovered 256 bytes and resolved four calls. Rebuilding 13,366 sources preserved all 18,441 previous matches.

Six circular list removal routines and five iterators share the link layout in `include/circular_list.h`. They added 1,528 bytes. The full rebuild checked 13,365 sources and retained all 18,430 previous matches.

The six-entry menu update at `0x00530BF4` added 136 bytes with five resolved relocation fields. Rebuilding 13,363 sources preserved all 18,429 previous matches.

The font metric lookup at `0x001ED9B8` and adjustment at `0x001ED75C` added 324 bytes. They share the map and iterator types used to register an override at `0x001ED900`. All 18 new relocation fields resolved. A full build of 13,362 sources retained all 18,427 previous matches.

The memory-card UI initializer at `0x0053141C` added 1,420 bytes. The EE packs two display positions and their shared scale into 128-bit values. The two menu setup routines each take six arguments. All 115 relocation fields resolved, Ghidra confirmed the full retail range and rebuilding 13,362 sources retained every earlier match.

The memory-card UI teardown at `0x0052E310` added 364 bytes. The pack request uses a pointer-sized local resource object. Two transitions use the retail float constants 1.0 and 0.03. All 38 relocation fields resolved, Ghidra confirmed every instruction byte, and rebuilding 13,361 sources retained the prior matches.

The base and complete path-behavior constructors at `0x00380110` and `0x003809E8` added 4,528 bytes. They select among eleven trip types. Passing three 32-byte names by value reproduced the 560-byte stack frame. All 274 relocation fields resolved, Ghidra confirmed both retail ranges and rebuilding 13,360 sources preserved every earlier match.

The 180-byte lookup at `0x0027CCFC` selects one of five record vectors from the high ID bits and indexes it with the low 12 bits. The 128-byte routine at `0x0027F834` appends a target pointer, two flags and a pair of matrices. All four relocation fields resolved, Ghidra confirmed both ranges and rebuilding 13,359 sources retained every prior match.

Five methods append to distinct record vectors and assign IDs from their respective ranges starting at 0x1000 through 0x5000. These methods and a second owner initializer added 1,240 retail bytes. All 38 relocation fields resolved. Ghidra confirmed all six ranges and the 13,358-source rebuild retained every prior match.

The base and complete face-material constructors at `0x00263EF0` and `0x00264680` added 3,872 bytes. Their ten name comparisons select expression, material and draw-order strings. All 252 relocation fields resolved, Ghidra confirmed both retail ranges and the 13,356-source rebuild retained every prior match.

Five game functions added 1,600 bytes. They initialize and tear down a record owner, rebuild its eight-child spatial tree, destroy the tree and release two lists of record pointers. All 53 relocation fields resolved. Ghidra confirmed the five ranges and the 13,355-source build retained all 18,408 earlier matches.

A nonempty-name test and a pointer selection by packed name added 148 bytes. Ghidra confirmed both ranges. Rebuilding 13,352 sources retained every earlier match.

Two C++ constructor entries at `0x00311464` and `0x00311B8C` added 3,664 retail bytes. All 38 relocation fields resolved and Ghidra confirmed both ranges. Rebuilding all 13,350 sources preserved every earlier address.

Nine vector append methods and three copy helpers led to four matches in the code that owns these vectors, including a six-vector collection constructor and a replace-or-append operation. Ghidra confirmed all 1,832 bytes. Rebuilding 13,349 sources preserved every previous address.

Twenty-three destructor entries, 29 functions that forward arguments to adjacent members and 13 functions that pass fixed defaults added 4,396 bytes. Ghidra confirmed all 65 instruction ranges. The full 13,348-source rebuild retained every previous address.

Five vector reserve methods, seven range erase methods and two copy helpers added 2,076 bytes. Ghidra confirmed all 14 instruction ranges and a full build of 13,345 sources preserved all earlier matches.

Four derived destructors inline the same cleanup of the member at offset `0x60`. Their separate complete-object entries in four retail vtables account for 176 matched bytes. All 12 relocated fields resolved, Ghidra confirmed all four ranges and the full 13,343-source rebuild retained every previously matched address.

Five allocator-backed vectors yielded 15 new matches across reserve, destruction, copy construction and uninitialized copying. Ghidra confirmed all 2,052 bytes. Rebuilding all 13,343 sources retained every previous address.

A vector insertion and its record assignment operator added 752 bytes with all 19 relocation fields resolved. Ghidra confirmed both retail instruction ranges. Rebuilding all 13,341 sources retained every previous address.

Eight vector helpers that copy records into uninitialized storage and one backward-copy helper added 824 bytes. The full build of 13,341 sources retained every earlier match.

The SDK data-cache range routines `_sceSDC` and `_sceIDC` added 328 verified bytes. Rebuilding all 13,341 sources preserved every previous matched address.

Fifteen allocator-backed vector routines added 5,008 bytes. Four timer and interrupt routines added 392 bytes. The full build of 13,340 sources verified every previous address as well as all 19 new matches.

The SDK disc initialization routine `sceCdInit` added 744 bytes. All 63 relocated fields resolved, and rebuilding 13,333 sources retained every earlier match.

Eight container functions added 2,548 bytes with 46 resolved relocation fields. The SDK packed-BCD conversion added 32 bytes. Rebuilding all 13,332 sources retained every previous match.

The SDK graphics readback routine `sceGsExecStoreImage` added 1,676 verified bytes. The checker resolved all 20 relocation fields. Rebuilding 13,326 source files preserved every earlier matched address.

Eight GCC 3.2 container functions contributed 1,804 verified bytes across tree entries, deque map initialization, and vector insertion. The full comparison preserved all previous matched addresses.

Two vector insertions and a deque clear added 928 bytes. Two copies of the SDK matrix transpose added 136. Ghidra confirmed every range, and rebuilding 13,322 sources preserved all 18,234 earlier matches.

Fifteen deque and vector functions added 4,892 bytes. GS path synchronization added 788 bytes, and two SPU memory routines added 324 with EE GCC 2.9-991111 and the x2.96 assembler. Ghidra confirmed all eighteen ranges. Rebuilding 13,321 sources preserved all 18,216 earlier matches.

Eleven C++ vector insertions added 5,884 bytes, and the SDK graphics path reset added 104. Ghidra confirmed all twelve ranges. Rebuilding 13,316 sources preserved all 18,204 earlier matches.

Seven C++ container routines added 2,244 bytes, five DMA queue routines added 404, and seven MPEG SDK routines added 160. Ghidra confirmed all nineteen ranges. Rebuilding 13,311 sources preserved all 18,185 earlier matched addresses.

One VIF packet routine added 340 bytes, two GCC vector insertions added 1,512, and MPEG motion-reference prediction added 1,796. Ghidra confirmed the bytes at all four addresses. Rebuilding 13,305 sources preserved all 18,181 previously matched addresses.

MPEG macroblock decoding added 1,368 bytes, five GIF and VIF packet functions added 452, and three C++ container functions added 556. Ghidra confirmed the nine new addresses. A rebuild of 13,279 sources preserved every earlier match.

Two MPEG motion routines added 1,656 bytes. Eight SDK routines covering cache ranges, DMA, event flags and development-kit settings added 188 bytes. Ghidra confirmed all ten ranges. Rebuilding 13,273 sources preserved every previous match.

Twelve SDPR2 sound-driver routines added 5,824 bytes. All 105 identified functions from `0x003C6D9C` up to `0x003CEF80` now match. MPEG reference-image DMA added 380 bytes. Ghidra confirmed all thirteen additions. Rebuilding 13,267 sources preserved every previous match.

MPEG reference-image copying added 656 bytes, a C++ string range constructor added 80, and a graphics display-offset service added 16. Ghidra confirmed all three ranges. Rebuilding 13,260 sources preserved every previous match.

Locale integer formatting added 588 bytes, MPEG color conversion added 448, and SDK kernel, controller and timer routines added 312. Ghidra confirmed all fifteen ranges. Rebuilding 13,257 sources preserved every previous match.

Two VU projection routines added 660 bytes, MPEG decoder creation added 568, and fifteen SDK and C++ library routines added 512. Ghidra confirmed all eighteen ranges. Rebuilding 13,252 sources preserved every previous match.

Three MPEG decoder routines added 1,752 bytes. Unwinding and locale support added 664 bytes, graphics packet accessors added 288, and an IOP status check added 40. Ghidra confirmed all thirteen ranges. Rebuilding 13,246 sources preserved every previously matched address.

Twelve SDK system-call wrappers used during TLB initialization added 192 verified bytes. Ghidra confirmed each range. Rebuilding 13,236 sources preserved all previous matched addresses.

MPEG motion compensation added 540 verified bytes. The kernel serial transmitter and three SIF loader functions added 152 bytes. Ghidra confirmed all five ranges. Rebuilding 13,235 sources preserved every previous matched address.

MPEG pack header parsing and decoder reset added 1,908 verified bytes. Five filesystem wrappers, a formatting routine and a SIF register setter added 224 bytes. Ghidra confirmed all nine ranges. Rebuilding 13,232 sources preserved every previous matched address, including the MPEG system header parser that now shares its bit reader.

MPEG sequence initialization and system header parsing added 1,252 verified bytes. Two disc callback routines added 364 bytes. Ghidra confirmed all four instruction ranges. Rebuilding 13,227 sources preserved every previous matched address.

Fourteen SDK routines added 3,080 verified bytes across MPEG picture decoding, disc drive commands and RTC calendar handling. Ghidra confirmed all fourteen ranges. Rebuilding 13,224 sources preserved every earlier matched address.

Eight SDK routines added 2,084 verified bytes. The EE disc-read wrapper accounted for 480 bytes, MPEG frame, field and slice handling added 1,236 bytes, and console settings added 368 bytes. Ghidra confirmed all eight ranges. Rebuilding 13,218 sources preserved every earlier matched address.

The MPEG extension dispatcher added 460 verified bytes. Another 33 kernel wrappers for display, memory translation and system control added 528 bytes. Ghidra confirmed all 34 ranges, and the 13,214-source rebuild preserved every earlier match.

The preceding batch added 30 SDK functions and 3,008 bytes across file I/O, SIF RPC, MPEG, timer conversions and interrupt calls. All 30 Ghidra ranges matched the US executable. Rebuilding all 13,210 sources preserved every earlier matched address.

MPEG initialization and 19 EE kernel calls added 480 verified bytes. The initializer stops both IPU DMA channels and clears their transfer counts before initializing the IPU. Ghidra confirmed all 20 ranges, and the full 13,207-source rebuild preserved all earlier matches.

Nine EE kernel calls for SIF DMA, chain setup and register access add 144 verified bytes. Ghidra confirmed all nine ranges. Rebuilding all 13,206 sources preserved every earlier matched address.

Nine DBC SDK routines add 2,184 verified bytes after local commit `634d1846`. They cover socket setup and deletion, device and connection status, and synchronous and asynchronous transfers. Ghidra confirmed all nine instruction sequences. The 13,205-source rebuild preserved every earlier matched address.

The EE kernel thread, semaphore and system settings call wrappers add 576 verified bytes across 36 addresses after local commit `472e0816`. They pass arguments in the kernel ABI registers and execute the MIPS syscall instruction. Ghidra confirmed all 36 ranges, and the 13,202-source rebuild preserved all earlier matches.

The PS2 system language and time-zone getters add 172 verified bytes after local commit `5ee474f3`. All nine relocated fields resolve. Ghidra confirmed both instruction sequences, and the 13,200-source rebuild preserved all earlier matches.

Eight EE kernel routines add 968 verified bytes after local commit `2b75f00f`. They cover StartThread, three interrupt-thread queue operations, three I/O error stubs and a DECI2 call. Ghidra confirmed the retail bytes for all eight routines. All 34 relocated fields resolve, and the 13,199-source rebuild preserved every previously matched address.

Three EE kernel routines add 292 verified bytes after local commit `02a48c4c`. They prepare arguments for ExecPS2, install debug exception handlers and validate a TLB entry index. All 16 relocated fields resolve. Ghidra confirmed the instruction bytes for each routine, and the 13,196-source build preserved all earlier matched addresses.

MPEG dual-prime prediction and motion-vector dispatch add 800 retail bytes after local commit `a1014e0d`. Ghidra confirmed both instruction sequences. All six relocated fields resolve, and the 13,193-source comparison preserved every earlier matched address.

Five MPEG SDK routines add 1,596 verified bytes after local commit `93541edb`. They implement picture header parsing, start-code dispatch, skipped macroblocks and two IPU wait paths. Ghidra confirmed all five instruction sequences, all 27 relocated fields resolve, and the 13,193-source comparison preserved every earlier match.

Seven IPU and MPEG SDK routines add 1,816 verified retail bytes after local commit `dd1dc460`, including IPU initialization, DMA interrupt handling, bit reading and decoder error recovery. Ghidra independently confirmed each routine. All 19 relocated fields resolve, and the full 13,193-source build retains every earlier match.

Seven SDK routines for IPU synchronization and DMA add 1,192 retail bytes after local commit `1cbdd254`. All 14 relocated fields resolve. Ghidra confirmed the instruction bytes for each routine, and the full 13,191-source build preserved every earlier matched address.

The MPEG stream-ID lookup and aligned work-buffer allocator add 276 verified bytes after local commit `464dfd47`. All seven relocated fields resolve. Ghidra independently confirmed the retail instructions, and the full 13,189-source build preserved each earlier match.

MPEG callback registration and two dispatch routines add 288 bytes after local commit `15577c28`. Ghidra confirmed their instruction bytes. The full 13,189-source build retained every previous address. The reference-buffer clear already had a source under its address-based name and contributes no new bytes.

The MPEG picture decode wrapper, frame output and delayed flush add 540 bytes after local commit `d212b971`. Ghidra confirmed the retail bytes for all three functions. All 15 relocated fields resolve, and the full 13,189-source comparison preserved every earlier match.

Two MPEG bit-buffer functions and the controller vibration-profile query add 416 bytes after local commit `9598baa0`. The R5900 Ghidra project independently supplied the same bytes. All five relocated fields resolve, and the full 13,189-source build retained every previous match.

Three SDK loadfile RPC functions add 716 bytes after local commit `218ebf0b`. They read and write IOP memory and request an ELF section from the loader. All 27 relocated fields resolve. A full comparison of 13,189 translation units preserved every previously matched address.

Twenty-seven SDK vector and matrix routines add 1,508 retail bytes after local commit `54ef722e`. They include the three axis rotations, rigid matrix inversion, vector normalization and homogeneous clipping. All 8 relocated fields resolve. A rebuild of 13,187 translation units preserved every previous match.

Eight SDK matrix, projection and clipping routines add 864 retail bytes after local commit `3c770e68`. All 18 relocated fields resolve. Rebuilding all 13,184 translation units preserved every previous match.

Seven timer, formatted-output and MPEG-2 header routines add 1,104 retail bytes after local commit `56990a0c`. All 35 relocated fields resolve. Rebuilding all 13,181 translation units preserved every previously matched address and size.

The first batch after local commit `a83efe87` adds 9 functions and 1,204 retail bytes. The EE timer and alarm routines, SIF reboot notification handlers and peripheral DMA buffer query resolve all 48 relocated fields. The full rebuild covered 13,180 translation units and preserved every previous match.

## First checkpoint

**Reached December 10, 2026.** That build exceeded the 30% code threshold by 46 bytes and the 61% function threshold by 1,210 functions.

**Checkpoint batch.** Compared with local commit `2682f87d`, 31 SDK functions add 6,352 retail bytes. They cover file reads and writes, 64-bit seeks, controller button profiles, MPEG picture setup and headers, and IOP module and heap queries. All 351 relocation fields resolve. A rebuild of all 13,176 translation units preserves every previously matched address.

Compared with local commit `5cadc59e`, twelve file-server RPC routines add 4,972 bytes. The directory, link and mount requests reproduce all 270 relocation fields. A rebuild of all 13,170 translation units preserves every previously matched address.

Compared with local commit `d991480a`, 20 memory-card client routines, five DMA transfers and two SIF RPC queue routines add 5,716 bytes. All 367 relocation fields resolve. The memory-card matches cover directory queries, semaphore handling and the DMA read-completion callbacks. A rebuild of all 13,169 translation units preserves every previously matched address.

Compared with local commit `adffbf20`, four SIF RPC routines, three timer routines and four interrupt wrappers add 940 bytes. All 30 relocation fields resolve. The interrupt wrappers call four distinct kernel syscalls. A rebuild of all 13,167 translation units preserves every previous match.

Compared with local commit `e7d760f5`, eleven GCC library functions add 1,956 bytes and four SDK functions add 284 bytes. These include both monetary amount conversions, locale construction and teardown, an MPEG decoder reset, and a timer conversion. All 84 relocation fields resolve. The fresh split places compiler-generated cleanup paths back inside their functions. It reduces the function denominator by six and excludes four bytes of alignment padding. A full rebuild preserves every previously matched address.

Compared with local commit `c9a76134`, the locale implementation constructors and integer format builder add four functions and 3,236 retail code bytes. All 177 relocation fields resolve. The fresh split separates two adjacent constructors and separates the format builder from the following static initializer. The two four-byte alignment gaps reduce the code denominator by eight bytes. Every previous match survives the full rebuild.

Compared with local commit `971fa993`, four GCC routines add 6,020 retail bytes. The locale integer and floating-point parsers account for 4,804 bytes. The C++ exception personality routine and the character-conversion facet lookup account for the remaining 1,216. All 137 relocation fields resolve. The full rebuild preserves every previously matched address.

Compared with local commit `db446953`, nine GCC routines add 6,180 matched bytes. They include all three virtual date readers for weekdays, month names and years, the format parser they use, widening formatted numeric text through the character facet, locale equality, stream output and two message-facet destructors. Every relocation in the nine functions resolves.

The retail date facet has separate virtual slots for three functions previously grouped into one. Fresh splitting also restored exception cleanup blocks to their owning routines. It excluded three four-byte alignment gaps and kept the total number of functions at 27,125. The new code denominator is 5,399,216 bytes.

Compared with local commit `fc58c394`, 27 new GCC locale functions add 8,676 retail bytes. These include currency formatting, named locale construction, facet destruction, and category replacement. Every relocation in these functions resolves. The currency formatter uses a 64-bit `long double` and matches 3,164 bytes, including 94 relocation fields.

The split now includes the 32-byte exception landing pad in the complete `ctype<char>` destructor at `0x004177C0`. The compiler emits both parts under one symbol. Regenerating the split reduced the function denominator by one and kept the code-byte denominator at 5,399,228.

Compared with local commit `85627923`, the February GCC locale and stream routines add 16 functions and 8,880 retail bytes. They include currency parsing, Boolean input and output, date and time parsing, character conversion and stream storage. The retail format strings distinguish the date and time functions. All new code relocations resolve.

Compared with local commit `6317ba9b`, the historical GCC file and string streams add 21 functions and 6,320 retail bytes. All relocation targets resolve for those functions. The three stream-buffer virtual tables and their type information also match the retail data.

Compared with local commit `c485e65c`, GCC’s `time_put<char>::do_put` adds 380 retail bytes. The time-formatting facet reads the locale at offset 0xA8 in `ios_base`. Its virtual slot and all nine call relocations match.

Compared with local commit `89f14f97`, four GCC stream-buffer functions add 832 retail code bytes. The putback helpers account for 292 bytes and bulk input and output account for 540 bytes. All six relocation fields resolve. The same source also reproduces three helpers at previously counted addresses.

Compared with local commit `ad8dc595`, four stream-buffer functions add 704 retail code bytes. Both string-buffer destructors, `setbuf` and file-buffer `xsgetn` match with all 29 relocation fields resolved. The virtual tables and the stream-buffer constructor identify the earlier libstdc++ putback layout.

Compared with local commit `dd37927a`, the GCC 3.2 collation hash adds 52 matched bytes at `0x00622368`. The collation virtual table identifies the method. Configuring the standard library for EE GCC’s 64-bit `long` reproduces its rotation. The method has no relocation fields.

At local commit `dd37927a`, the revised split counted two more functions and 20 fewer retail code bytes than the previous split. GCC’s function sizes and the locale virtual tables place exception cleanup code inside its owning methods. Expat’s final start-tag switch case belongs to the scanner at `0x003E1288`. These corrections lower the 30% target by six bytes. All previous matches retain their addresses and sizes.

Compared with local commit `6291c7cb`, 16 additional functions match 4,952 retail code bytes. All 146 relocation fields resolved. Expat’s start-tag scanner accounts for 1,208 bytes. The GCC 3.2 locale headers account for 3,744 bytes across ten numeric input overloads, four monetary format accessors and one collation method.

Compared with local commit `1c9db439`, 13 additional functions match 1,864 retail code bytes. All 32 relocation fields resolved. The bundled GCC 3.2 headers reproduce three string members, eight stream-buffer members and two numeric formatting members. The string allocator helper also matched at a previously counted address.

Compared with local commit `adaccbf2`, 45 additional functions match 12,432 retail code bytes. All 104 relocation fields resolved. Nineteen vector insertion routines account for 10,352 bytes. The other matches are 24 routines that copy records into uninitialized storage and two that fill a range.

Compared with local commit `23180b4c`, 81 additional functions match 6,056 retail code bytes. All 337 relocation fields resolved. The batch includes 54 destructor entry points across 44 classes, 23 forward and backward record-copy routines, three angle-wrapping routines and one field-by-field assignment.

Compared with local commit `4fa8796c`, 36 additional functions match 3,704 retail code bytes. All 199 relocation fields resolved. The batch includes 29 game routines that pass or look up 32-byte keys and seven numeric input conversions. Seven of the key lookups fall back to entry zero when the requested key is missing.

Compared with local commit `38c6941b`, 49 additional functions match 8,768 retail code bytes. All 523 relocation fields resolved. Nine routines share the initialization of a 28-byte record. Other matches include four slot updates and routines that construct 32-byte keys in aligned stack storage.

Compared with local commit `b002551c`, 65 additional functions match 7,480 retail code bytes. All 431 relocation fields resolved. The double and long double num_put conversion routines match at -O2. Nine game routines look up a 32-byte key and use the returned word as a floating-point scale factor.

Compared with local commit `18413567`, 57 additional functions match 7,500 retail code bytes. All 156 relocation fields resolved. The batch includes 38 object allocation routines and 16 number-formatting routines. The num_put virtual table and its callers identify the numeric type for each of the six sprintf overload paths.

Compared with local commit `46ede351`, 42 additional functions match 7,044 retail code bytes. All 467 relocation fields resolved. The additions include paired destructors, eight handle dispatch routines, and a loop that advances through 16-byte records.

Compared with local commit `e6b7c51a`, 16 additional functions match 2,788 retail code bytes. All 193 relocation fields resolved. Six selection update routines reuse a stack slot for name arguments. The remaining matches include name queries, name sequences and two object cleanup routines.

Compared with local commit `de7e35b8`, 44 additional functions match 6,572 retail code bytes. All 504 relocation fields resolved. Thirty-seven callers make a stack copy of a 32-byte argument. Seven C++ routines reuse instruction patterns from PR #6.

Compared with local commit `e1d0d1d1`, 110 additional addresses match 11,668 retail code bytes. The EE comparisons resolved all 596 relocated fields across these functions.

- AutoMoo's [PR #6](https://github.com/Open-Ape/ae3-decomp/pull/6) contributes 93 new matches and 10,200 bytes. These include both 240-byte GZDeflator constructors and three LuaScript methods. The other 52 proposed addresses already had local matches.
- AutoMoo's [PR #7](https://github.com/Open-Ape/ae3-decomp/pull/7) contributes 17 new matches and 1,468 bytes, including callers that copy a two-quadword struct by value. Nine proposed addresses already had local matches.

Compared with local commit `afc24e6c`, 90 additional functions match 8,296 retail bytes. The individual comparisons resolved all 284 relocation fields.

- The 25 routines in [vertical_probes.c](../src/vu0/0016/vertical_probes.c) probe along the Y axis. On a hit they replace the input point's Y coordinate and preserve the bits of X, Z and W. Eleven [update wrappers](../src/m2c/0016/vertical_probe_updates.c) copy the object's position and store the probe result. Together they cover 4,128 bytes.
- The splitter prints some EE `cvt.w.s` instructions as annotated `.word` directives. The batch drafter now recognizes the instruction encoding and extracts its two FP register numbers. This recovered 18 functions covering 1,800 bytes. A single-function run through the standard drafter and EE checker reproduces `func_0049EC94`.
- Other additions include the 232-byte `func_00537E90` initializer and the 136-byte `func_003BD238` switch. The switch preserves the final table entry at index 35.

Compared with local commit `2d73d30a`, 140 more functions match 23,244 retail bytes with all 1,278 relocation fields resolved.

- Five upstream newlib math functions account for 5,380 bytes. Keeping calls to `fabs` and `fabsf` out of line reproduces the 2,044-byte `__ieee754_powf` and both argument-reduction kernels. Three libc routines add 300 bytes.
- The EE GCC 991111 SDK build adds 13 functions and 968 bytes. Game code adds 119 functions and 16,596 bytes. The 772-byte `func_00291918` reconstructs the allocation and setup sequence with integer and floating-point arguments. The 548-byte `func_00324A90` uses four packed equality tests. Two recursive traversals at `0x00239B18` and `0x00239BE4` forward the packed input to the child predicate and advance the output cursor by one element per hit.

The preceding batch, measured against local commit `0fdb2566`, matched 189 more functions covering 20,352 retail bytes, including all 1,172 relocated fields. Supplying read-only float constants, recovering callee argument types and varying how m2c represents saved registers produced matches across the executable. These include `func_0010F1B0` (456 bytes), `func_0048489C` (392 bytes), and the ten-case selection switch `func_0053A400` (288 bytes). The switch uses the callee's verified pointer/float signature and retains the table base in a register before adding the selection offset.

The earlier checkpoint added 134 retail addresses and 27,204 bytes over `ef2e3767`.

- **Branch routines, verified.** `src/m2c/0036/func_00362C1C.c` (120 bytes) and `src/m2c/0053/func_00536C50.c` (248 bytes) now reproduce the branch-likely delay slots, with all 31 relocation fields resolved. Weak singleton declarations prevent the speculative load; the sources explicitly mark that linkage as a code-generation hypothesis, not recovered original linkage.
- **Animation-name switch, verified.** `src/m2c/0011/func_00116B30.c` matches all 1,668 bytes and resolves all 299 relocation fields. Its 177-entry jump table selects 98 distinct source records and defaults for the other 79 IDs. Removing `const` from the external record declarations restored retail copy scheduling. The earlier host checks covered all 177 IDs and five out-of-range inputs.
- **Record traversal and camera setup, verified.** `src/m2c/0021/func_0021AFB8.c` matches all 92 bytes. `src/lib/graphics/func_003BAF98.c` matches 2,156 bytes with 49 resolved relocation fields, using that folder's EE GCC 030926 and `-O2 -G0` settings.
- **Template families, verified.** New matches include SDPR2 callbacks, packet writers, container iterators and destructors, and C++ compiler thunks. `tools/shape_transfer.py` now retains static inline helpers. Transferred structure offsets, element sizes and helper callees still need inspection and EE checking.
- **Switch and float recovery.** The continuation checked 251 switch drafts beyond the animation routine. Successful repairs included virtual methods returning `void`, byte-based table indexing, explicit default-sharing cases, float parameter prototypes and actual float literals. The 1,276-byte `func_002D89D8` is one verified example. `tools/m2c_batch.py` now supplies eligible 4/8-byte read-only float pools to m2c, preserves mixed address/integer uses and float parameter prototypes, and leaves `M2C_FIELD` macro dereferences intact.
- **Largest functions, outstanding.** `func_00248E74` now compiles to 10,624 bytes against 10,600 in retail. Its recovered vector buffer and copy cursors pass a focused instruction-model check. The active input reproduces the final values at all 14,096 externally written byte addresses and both delay-loop call arguments. Stack allocation and code generation still differ. `func_0021498C` (12,720 bytes) needs stack and argument recovery, and `func_0022F058` (12,348 bytes) also needs VU and unaligned-load support.
- **Remaining relocation checks.** The build at `afc24e6c` resolved 88 previously open relocation fields. Of the 107 previously counted functions with open fields, 41 now have every relocation resolved and 66 still have open fields. These improvements are separate from the 140 newly matched addresses.

## Reproduce the measurements

All 13,158 translation units passed an EE build. The build used 12 isolated runs of `tools/build.sh`, partitioned by whole source directories to preserve compiler settings, headers and skip lists. The union of passing addresses retains all 17,641 previous matches. All four source files contributing new matches passed their individual retail comparisons.

After an EE build, run `python3 tools/progress.py --largest-unmatched 25` to print both totals and rank the remaining addresses by retail size. Use `bash tools/check_one.sh path/to/file.c --diff` for a C or C++ source candidate. For a symbol-map-only change, compare the affected EE objects with `tools/compare_obj.py --unresolved`, then check the entire saved object set for regressions. Count each retail address once. A draft, a size match or a functional test alone earns no match credit.

At each checkpoint run `bash tools/build.sh` over `src/` and save the exact totals with the commit. To reproduce the three large drafts, put their three `func_XXXXXXXX` names on separate lines in a local file and run `python3 tools/m2c_batch.py LIST build/large-drafts --chunk 1` after installing m2c in `toolchain/m2c`. Generated drafts belong under `build/` until the EE checker passes.
