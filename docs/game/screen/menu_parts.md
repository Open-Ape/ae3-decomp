# The building blocks of the menus

Sources: [menu_parts.h](../../../include/game/screen/menu_parts.h), [menu_parts.cpp](../../../src/game/screen/menu_parts.cpp), [Task_callHandler.cpp](../../../src/game/screen/menu_parts/Task_callHandler.cpp).

The title, the menus and the two-player games are put together from the classes of this file.

**Tasks.** A menu is a class below `TaskList`. Its constructor adds tasks with `createTask`, each with a name and a method of the menu, and its owner calls `TaskList_update` every frame until that returns 0: then no task is left and the menu is deleted. A method is a `switch` over `Task_getStep`:

| Function | What it does with the step |
|---|---|
| `Task_nextStep`, `Task_setStep` | goes on |
| `Task_pushStep(task, step, frames)` | puts another step on top, for example a fade: it runs for so many frames, or for 0 until `Task_popStep` |
| `Task_setStep(task, TASK_PAUSED)` | the method is not called until somebody else sets a step |
| `Task_setStep(task, TASK_ENDS)`, `delete task` | the end |

A task can also change its method: `Task_pushHandler` and `Task_popHandler` keep up to eight of them with their steps. The opponents of the fist game do this (`ApeFistComputer_think`). Tasks find each other by name (`TaskList_find(menu, "BackGround")`), mostly to set the step of the other one.

Each list has 32 groups, which run in order; the menus use 16. A second list has all tasks of the game (`getAllTasks`). They are entered and taken out, but nothing in the game goes through it.

**Cursor grids.** `CursorGrid` is a cursor on cells and draws nothing. A cell of 0 or more can be chosen; at a `CELL_STOP` the cursor stays, a `CELL_SKIP` is passed over, a `CELL_WRAP` behind the last cell leads to the other end. The size is one more than asked for in both directions, for these marks. `TextMenu` adds a text to each cell and a pointer that slides to the chosen one. `YesNoMenu` is a question with two answers; `place.x` is 0 for yes and 1 for no. All but one of the menus open it with "no" chosen.

**Chosen pictures.** `FocusSprite` has a scale and a color for each of its two looks. `FocusSprite_changeFocus` starts states 1 to 3 (grow, swing, rest) or 4, 5, 0 for the way back. The swing is a sine around the new scale, with its own speed for the start, after half a turn and after each full turn. Units: seconds, turns per second, colors from 0 to 255 with 128 for full brightness. The zodiac pages set all of it (`fortune_calendar_today.cpp`).

**Surprising**

- The destructor of a task calls its method once more if a last step or handler is set. No caller of the two functions that set them was found.
- `TaskList_findNext` overlooks the task directly behind the one it has found, and can leave its group. So `TaskList_deleteNamed` would leave every second task of a row with one name. The game never calls these functions; who adds a menu should know it.
- The same destructor compares the wrong link for the list of all tasks (see the comment there). It does no harm, because nothing updates that list.
- `FocusSprite_fade` can only fade to a color that is at least as bright with the focus as without it. In the other case the color runs away from its goal, and the state never ends.
- Only `colorTimes[0]` is read. The time for the way back, which the zodiac pages set as well, does nothing.
