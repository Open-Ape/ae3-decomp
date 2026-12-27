# The list of stages and areas

Sources: [world_info.cpp](../../../src/game/game/world_info.cpp), [world_info.h](../../../include/game/game/world_info.h)

The game is divided into **stages**, and each stage into one or more **areas**, the maps that are loaded one at a time. Both have
names, and the rest of the game asks this file about them by name: most of all "to which stage does the current area belong"
(`findArea(stage_getAreaName())->stage`) and "which stage comes next" (`findNextStage`).

## Where it comes from

`worldInfo_load` runs when the game starts. It reads the XML file `worldinfo3` from the folder `/startup`:

| Element | Attributes | Becomes |
|---|---|---|
| `world` | `stage_num`, `area_num` | the size of the two lists |
| `stage` | `name`, `norma`, `trial_norma`, `trial_gold`, `trial_silver`, `trial_bronze`, `note` | a `StageInfo` (0x40 bytes) |
| `area` | `name`, `bgm`, `se`, `frameskip`, `note` | an `AreaInfo` (0x70 bytes) of the stage in which it stands |

`WorldInfoParser` does it, a class below `XmlReader` ([xml_reader.h](../../../include/game/xml_reader.h)). The order in the file is the
order of the stages in the game: a stage is often known by its number in the list (`findStageNumber`), and loops go from one number to another.

- `norma` is the number of monkeys to catch while the stage is the one up to which the player has come (`stage_progress`). In earlier
  stages all monkeys are to be caught (`stage_countMonkeysToCatch`). `trial_norma` is the number for the time attack (`presentStage_countMonkeysToCatch`).
- `trial_gold`, `trial_silver` and `trial_bronze` are the longest times for the medals: seconds in the file, hundredths of a second in memory.

`worldInfo_unload` frees the lists when the game ends. The main loop can also unload all data and load it anew (`game_restart`); then both
functions run in between.

## In memory

| Address | Name | |
|---|---|---|
| `0x00772748` | `worldInfo_instance` | both lists and a map from names to entries for each; made at its first use |
| `0x00691FD8` | `worldInfo_stages` | the stages again, for quick access |
| `0x00691FDC` | `worldInfo_stageCount` | their number |
| `0x006EF5B0` | `trainingGadgets` | areas `tg_...`: which gadget is practised there |
| `0x006EF630` | `trainingCostumes` | areas `tb_...`: which costume is practised there |

## Surprising

- `world` has to give both numbers before the first `stage`: nothing checks that the lists are long enough.
- A boss stage is recognized by its name only: it begins with `boss` or `specter`.
- `findNextStage` of a name that does not exist is the first stage, because the number of an unknown stage is -1.
- The memory of the `note` texts is never freed.
