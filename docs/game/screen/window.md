# Windows with a text, and the steps of a menu

Sources: [window.h](../../../include/game/screen/window.h), [window.cpp](../../../src/game/screen/window.cpp), and five functions in the folder [window](../../../src/game/screen/window/).

The original file has three classes that know nothing of each other.

## WindowManager

One object of 0x1000 bytes with 128 windows; `windowManager` (0x006A5B08) points to it. Nobody owns it: each user looks whether the pointer is null and makes the object then.

A window is an index. It has a frame, which is a layout of pictures from a file, and one text, which is the handle of a `TextLabel`.

| Kind | Frame | Users |
|---:|---|---|
| 0 | `ui_window` | questions with yes and no (`YesNoWindowImpl_construct`) |
| 1 | `wnd_type_a` | the pictures of `/etc/secret` (`SecretScreen_run`), the last screen of the demo (`TrialEnding_run`) |
| 3 | `wnd_type_c` | the clip viewer, which sets its edges |
| 4 | `textwindow_l` of the film studio | help and messages of the studio |
| 5 | none | single texts: entries of the menus, titles; questions that bring no text |

**Life of a window.** `WindowManager_open` takes the first free one and shows the frame. `WindowManager_showMessage` (a text from a file, by its key) or `WindowManager_showText` (a text as it is) makes the text and puts it to the place that fits the kind; calling them again replaces the text. After that the functions `setText...` change it. `WindowManager_close` removes both.

The frames of the kinds 0 to 3 come from the archive `/static`, file `ui_static`; the one of kind 4 from `/cinema/static`, file `ui`.

## StepRunner

The state machine of seven menus and screens, for example the pause menu (0x006925C8), the costume menu (0x00692010) and the start of an area (0x006477F0). A step is a function that is called once per frame. It asks `begun` to know its first frame, and calls `StepRunner_change` when the next step is due.

The eight functions behind it (`increase`, `decrease`, `cycleUp`, `cycleDown`, each for floats and whole numbers) count a value up or down to a limit. The steps use them for fades: 0.08 per frame from 0 to 1.

## LayoutPlayer

Plays the motion of a layout once or in a loop. Only `boss::Cutin` uses it: `load`, `play`, then `advance` and `draw` in each frame until `hasEnded`, then `unload`.

## What is surprising

- If all 128 windows are open, `WindowManager_open` uses the index -1 and writes in front of the object.
- `WindowManager_setRect` and `WindowManager_setOffset` do not move the text. It follows when it is set the next time, or with `WindowManager_setTextOffset`.
- `WindowManager_setTextSize` and the sizes that belong to the kinds count only for texts with the style `default`; every other style in `font_desc.exdb` keeps its own size.
- The questions give their window four edges, but `WindowManager_setRect` does nothing for their kinds.
- `WindowManager_setOffset` calculates the corner for the text with 0.1 and 0.4, which is about the place of the frame of kind 4, whatever the kind is.
- The Japanese version of `LayoutPlayer_advance` goes on by the real time of a frame; the later ones count frames and draw whole frames only.
- The destructors of all three classes are empty: windows and layouts must be closed before.
