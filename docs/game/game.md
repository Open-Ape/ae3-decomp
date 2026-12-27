# The frame of the game: stages, scenes, and what the player has

Sources in [src/game/game](../../src/game/game), headers in [include/game/game](../../include/game/game). These files hold the game together: which scene runs, what
an area of a stage needs, what is counted and saved. The player, the monkeys and the enemies are elsewhere; they ask here.

## From the title to the first monkey

1. **A scene runs.** The title, the screen before a stage, an area of a stage, a film: each is an object of a class below `Scene`, and exactly one exists.
   `SceneSwitch_update` calls it once per frame; it hands back the scene that follows. → [scene_switch](game/scene_switch.md)
2. **The screen before a stage** shows what is to be done and then makes the scene of the stage. → [stage_start](game/stage_start.md)
3. **`FieldScene`** is one area. It loads the files, makes the objects, and ends when the player goes through a door, finishes the stage or loses. "Game over" is in the
   same file. → [field](game/field.md)
4. **`area_load`** makes everything that the area needs, and `area_addProcesses` writes the list of all that runs in each frame, in its order. This is the page to read when you
   want to know when something happens. → [stage_load](game/stage_load.md)

## What is remembered

| What | Where | Lives |
|---|---|---|
| lives, energy, costumes, gadgets, chips, caught monkeys | `playerStatus` | as long as the program; in the save |
| numbers with a name that belong to the game (`stage_progress`, `game_mode`, ...) | `getGameValues()` | as long as the program; in the save |
| numbers with a name that belong to a stage or an area | `getStageValues()`, `getAreaValues()` | until the stage ends |

All of them are in [play_status](game/play_status.md). The scripts of the stages read and write the same values by their names, so a name that you find in a script is found
there too.

## The pages

| Page | What it is about |
|---|---|
| [scene_switch](game/scene_switch.md) | scenes, one after the other, and the list of processes of a scene |
| [field](game/field.md) | the scene of an area; "game over" |
| [stage_start](game/stage_start.md) | the screen before a stage |
| [stage_load](game/stage_load.md) | what an area needs, and the order of a frame |
| [world_info](game/world_info.md) | the list of stages and areas: which comes next, how many monkeys, what must be caught |
| [play_status](game/play_status.md) | what the player has, values with names, the copy for a new try |
| [transmitters](game/transmitters.md) | what the Monkey Radar can find; which gadget or costume comes before a new stage |
| [trial](game/trial.md) | the time attack: best times, medals |
| [chip_items](game/chip_items.md) | chips, biscuits, energy: lying in the stage or dropped; combos |
| [drop_item](game/drop_item.md) | what enemies and boxes leave behind |
| [chip_helpers](game/chip_helpers.md) | their kinds; is a point in water |
| [damage_config](game/damage_config.md) | kinds of hits and how everybody reacts to them |
| [line_hit](game/line_hit.md) | what a line hits first: walls, floors |
| [stick_input](game/stick_input.md) | the sticks: direction in the world, turns, shaking off |
| [vibration](game/vibration.md) | the vibration of the controllers |

## Where to change things

- **Order and conditions of the stages**: no code. The file that [world_info](game/world_info.md) reads has them.
- **What a hit does to somebody**: the file `damageconfig`, see [damage_config](game/damage_config.md).
- **What the player begins with, and the limits** (99 lives, 9999 chips, room for pellets): `PlayerStatus_reset` and the functions `PlayerStatus_add...` in
  [play_status](game/play_status.md).
- **How long dropped items stay, how many there can be, when a combo begins**: the constants at the top of `chip_items.cpp`, and `ChipItemManager_updateChipCombo`.
- **What enemies and boxes leave behind**: the file `dropitemprof.exdb`, see [drop_item](game/drop_item.md).
- **What the radar shows**: `TransmitterKind`, see [transmitters](game/transmitters.md).

## Not read yet

Start of an area (`area`, 0x00203E10) and which monkeys are in which stage (`monkey_map`): their functions have names, but
their sources are not together yet; [files.tsv](files.tsv) says where they are. The state of the game as a save file
(`status_marshaler`) is described in [menus.md](menus.md#a-saved-game).
