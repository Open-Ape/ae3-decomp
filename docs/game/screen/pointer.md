# The pointer of the menus, and the answers yes and no

Sources: [pointer.h](../../../include/game/screen/pointer.h), [pointer.cpp](../../../src/game/screen/pointer.cpp).

Two classes without virtual functions. Both show layouts, which are groups of pictures from a file. `struct Layout` is in [window.h](../../../include/game/screen/window.h).

## MenuPointer

The pointer that slides to the chosen entry of a menu. Every menu that has one owns it, as a member or as a pointer to 0x60 bytes: `TextMenu`, the pause menu (0x006925D4), the choice of the gadgets, the options in the title, the lists of the film studio, the memory card screen, the choice of the language.

| Call | When |
|---|---|
| `MenuPointer_load` | makes the pictures of the layout `ui_pointer` in a layer of sprites. The pointer is still invisible |
| `MenuPointer_show`, `MenuPointer_fadeTo`, `MenuPointer_moveTo` | give it its flag, its opacity and its place |
| `MenuPointer_moveTo` | again, whenever another entry is chosen; some menus call it in every frame |
| `MenuPointer_update`, `MenuPointer_draw` | once per frame |
| `MenuPointer_unload` | removes the pictures. The destructor does it too |

A menu asks the layout for the place of the chosen entry (`Layout_getPicturePoint`) and adds a small distance to it.

**Movement.** The last argument of `moveTo` and `fadeTo` is a speed, not a time: in every frame the value goes this part of the way that is left. 1 arrives with the next update, 0.2 is a soft movement, 0 sets the value at once.

## YesNoAnswers

The words yes and no with a pointer at one of them: the layout `ui_yesno` with the pictures `yes1` and `no1`, and a `MenuPointer`. The question itself is a window or a text of the menu. The class reads no buttons: the menu does and calls `YesNoAnswers_choose`; when a button accepts, it asks `YesNoAnswers_isYes`.

The chosen word and the pointer have the full opacity, the other word half of it.

Users: `YesNoMenu` in [menu_parts.h](../../../include/game/screen/menu_parts.h) and 25 functions of the film studio. The common question of the other menus (`YesNoWindowImpl_construct`) does the same with code of its own and uses only the pointer.

## What is surprising

- The answer yes has the number 0 and no the number 1. The third argument of `YesNoAnswers_load` says whether no is chosen at first; the pages of the film studio always do that.
- `YesNoAnswers_load` sets the goal of the pointer twice. The second one wins; it has the distance for no also when yes is chosen. Nobody sees it, because every caller sets an offset and chooses again.
- `YesNoAnswers_setOffset` moves the words but not the pointer. It follows with the next `YesNoAnswers_choose`.
- The place and the opacity go by frames, the motion of the pictures by the time (60ths of a second). The motion runs once and stays at its last frame. It is applied after the place and the opacity, so it must not have keys for these two.
- `MenuPointer_setUnused` sets a third value with a goal and a speed. Nothing calls it and nothing reads the value.
- `MenuPointer_load` gets the file only for the sake of one caller: the choice of the language (`LanguageSelectScene_update`) brings its own file, `ui` in `/etc/langselect`. All others pass `ui_static` in `/static`. The Japanese version has no choice of the language, and no parameters for the file.
