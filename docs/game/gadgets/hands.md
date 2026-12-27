# No gadget: the hands

Sources: [hands.h](../../../include/game/gadgets/hands.h), [hands.cpp](../../../src/game/gadgets/hands.cpp).

Gadget number 0 has the name `hnd` in the list of gadget names (`D_006971A8`). It stands for an empty hand and has no model.

**When the player has it.** The normal clothes make it together with all other gadgets (`Hands_create`, place 0 of `PlayerCostume::gadgets`). It comes into the hand when the net or the club is lost (`NormalCostume_loseGadget`), and also whenever a gadget is chosen that is lost (`NormalCostume_takeGadget`). Two costumes have it as their only gadget: number 7 (`ApeCostume_construct`), and number 6 for the first of the two heroes (`HeroCostume_construct`; the second one has a weapon there).

**What it does.** In the normal clothes the right stick still makes the player swing; the two costumes do not use these swings. The usual state of the player in the normal clothes has one function for each gadget (its constructor `NormalCostumeState_construct_base` copies them from 0x0070DD90 on) and calls the one of the current gadget every frame (`NormalCostumeState_chooseAttack`). Number 0 is `hands_createSwing`, which makes one of three states (each a `SwingAction`, which is a `PlayerState`). Their original names are the same as those of the club, so the classes here begin with `Hands`.

| class | original name | when | motion | ends |
|---|---|---|---|---|
| `HandsLieSwing` | `LieSwing` | the player lies on the ground | `lst_s_clb2` | from frame 40 by crawling, or with the motion |
| `HandsJumpSwing` | `JumpSwing` | in the air | `lst_s_clb3` | with the motion or on the ground |
| `HandsStandSwing` | `StandSwing` | on the ground | `lst_s_clb1` | from frame 40 by walking, jumping or lying down, or with the motion |

If the player wants to swing again at the moment of landing, a `HandsStandSwing` follows the `HandsJumpSwing`.

**The joke.** The swings sound like those of the club (`Mech_MECHBO_Swing`, voice line 3), but there is nothing in the hand, and the player notices it: another face at frame 19, voice line 15 (`PC_VO_GachaMech_Swing`) at frame 32, the last face at frame 33 (`hands_updateReaction`). `lst` in the names of the motions probably means "lost".

**They hit nothing.** `Swing::hitFrom` keeps the -1 of its constructor, so no hit is ever made. Monkeys in front of the player get a message all the same when the swing begins (`PlayerBody_warnMonkeys`): up to 30 units away standing and in the air, 20 units lying. What they do with it was not looked at.

**Numbers.** All of them are constants in the program; there is no table of settings for the hands.
