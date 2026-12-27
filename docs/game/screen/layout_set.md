# Animated layouts of a menu

Sources: [layout_set.h](../../../include/game/screen/layout_set.h), [layout_set.cpp](../../../src/game/screen/layout_set.cpp) and three small files in
[src/game/screen/layout_set](../../../src/game/screen/layout_set).

A menu is drawn from layouts: groups of pictures with a motion, made with a tool and stored in archives. `LayoutSet` holds up to 32 of them under numbers.
The title, the fortune shop, the menus of Mesal Gear Solid and some others have one as a member.

- `GameLayoutSet_load` reads a layout into a slot. `GameLayoutSet_takePicture` gives another slot one picture of it, so that this picture can have a time and a mode of
  its own, for example the entry of a menu that is chosen.
- The menu then writes into the lists of the set directly: `modes` (play once, in a loop, backwards, stand still, hidden), `times`, `starts`, `ends`, `offsetX`, ...
- `GameLayoutSet_update` shows all slots in every frame and moves their times on. Pictures are switched on for one frame only, so a slot in the mode
  `LAYOUT_LEFT_ALONE` or a set that is not updated disappears by itself.
- A slot owns its layout if it plays the whole of it. Removing it frees all slots that borrow a picture from it.

The motion has four tracks: the place, the part of the texture, the size and the opacity. A slot can leave some of them out (`tracks`).
