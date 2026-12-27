# The keys of the menus

Sources: [menu_keys.h](../../../include/game/screen/menu_keys.h), [pad_input.h](../../../include/game/screen/pad_input.h), [menu_keys.cpp](../../../src/game/screen/menu_keys.cpp).

Menus, dialogs, the fortune pages and the scenes with a choice seldom look at buttons themselves. They ask `MenuKeys_get` for one of ten keys (`MenuKey`):

| Key | Buttons |
|---|---|
| up, down, left, right | the direction buttons, or the left stick pushed to more than 0.8 (1.0 is the rim, the dead zone is taken off) |
| accept | CIRCLE or CROSS |
| back | TRIANGLE or SQUARE |
| previous, next | L1 or L2, R1 or R2 |
| start, select | START, SELECT |

**The objects.** `menuKeys` (0x00699D38) has one `MenuKeys` for each of the two controllers. They are variables of the file: `menuKeys_initialize` clears them at the start of the program, and they are never made or removed after that.

**Every frame** the main loop calls `game_update`, which first lets `pads_update` read the controllers into `pads_states` (two `PadInput`) and then calls `menuKeys_update`. For each controller `PadInput_getMenuKey` finds the key and `MenuKeys_update` compares it with the last one: another key is new and begins with 0 frames, the same key counts one frame more.

**Repeats.** The caller of `MenuKeys_get` says how a held key repeats (`KeyRepeat`); a new key is always reported at once.

| Value | First repeat | Then |
|---:|---|---|
| 0 | never | |
| 1 | after 32 frames | every 16 frames |
| 2 | after 24 frames | every 8 frames |
| 3 | after 24 frames | every 4 frames |
| 4 | after 24 frames | every 4 frames, from 62 frames on every 2 |

Value 3 is what the cursor of a button grid (`PointCursor_update`) gets from its constructor. There is no table of settings: the numbers are constants in the program.

**What is surprising**

- Only one key counts at a time, in a fixed order: start, select, accept, back, previous, next, up, down, left, right. A direction that is held is lost while accept is down, and it is a new key again after that.
- CIRCLE and CROSS are the same key, and so are TRIANGLE and SQUARE: changing from one to the other without a gap is not a new press. This is so in all three versions, so no version had to exchange accept and back.
- Asking does not use the key up. A menu that opens another one can pass the same press on to it.
- The button bits are in an order of the game's own. The table `pads_buttonNumbers` says which button of the controller library each of the 16 bits stands for.
- `MenuKeys_reset` has no caller in the program.
