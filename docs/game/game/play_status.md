# The state of the game

Sources: [player_status.h](../../../include/game/game/player_status.h), [play_status.h](../../../include/game/game/play_status.h),
[play_status.cpp](../../../src/game/game/play_status.cpp), [playStatus_endStage.cpp](../../../src/game/game/play_status/playStatus_endStage.cpp).

**What the player has** is one struct, `playerStatus` (`PlayerStatus`, 0x00649910): lives, energy, costumes, gadgets and their buttons, pellets, R.C. Cars,
dances, chips, one flag for each of the 570 monkeys and one for each of the 259 things of the shop. Everybody reads the fields directly; the functions
`PlayerStatus_add...` keep a value within its limits.

**Everything else** lies in tables of named values (`ValueTable`), each made when it is asked for the first time:

| function | what for | emptied |
|---|---|---|
| `getGlobalValues` | passwords that were typed in, the progress of the survival game | never |
| `getGameValues` | `stage_progress`, `enter_<area>`, `secret_monkey_<n>`, `conte_<stage>`, the options | by a new game |
| `getStageValues` | `game_mode`, where a lost gadget lies | by the next stage |
| `getAreaValues` | what the scripts store with `area_set_flag`; one table for each area | by the next stage |

`PlayerStatus_write` puts the player's values into such a table too, under names like `player_left` or `capture_flag_12`: these are the
original names of the fields, and they are how the save on the memory card is built.

**A stage.** `playStatus_beginStage(area, mode)` empties the tables of the last stage, stores the mode, ends a change of clothes and makes a packed copy of
everything (`PlayStatusBackup`). If the player gives up and starts again, `playStatus_restoreStageStart` brings that copy back.
In all modes but the usual one a `LoadoutBackup` is made as well:

| `game_mode` | the player starts with |
|---|---|
| 1, 2: tutorial `tg_...`, `tb_...` | only the gadget or the costume that it is about |
| 3: time attack | no caught monkeys, no chips, full energy, nine pellets of each kind |
| 4: film | the same without the pellets, and an empty table of the game: the stage is as on the first visit |

`playStatus_endStage` gives all of it back. A gadget that stays behind is noted in `last_gmecha_state` (`stolen` or `lost`).

**For modders.** The start of a new game is `PlayerStatus_reset`: 3 lives, energy 100, one costume change, the Monkey Net (gadget 2) on the second
button, 9 pellets of each kind at most, and thing 229 of the shop. The options at the first start are in `playStatus_setDefaultOptions`.

**Surprising.** The options are part of the saved game and not a file of their own. So four functions copy all thirteen of them aside
and back before and after they change the table. The Japanese version forgets `quick_costume_type` after a film.
