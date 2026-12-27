# What the Monkey Radar can find, and the gadgets before a stage

Sources: [transmitters.h](../../../include/game/game/transmitters.h), [watched_target.h](../../../include/game/game/watched_target.h),
[transmitters.cpp](../../../src/game/game/transmitters.cpp). The insertion into the list (`vector_insert_Transmitter`,
`vector_copy_Transmitter`) is code of the C++ library and stands with its other vectors.

## Transmitters

A **transmitter** is a thing in the area that can be found: name, matrix, kind (`TransmitterKind`), 0x70 bytes. The list of them
does not remember anything; it is made anew in every frame:

1. `transmitters_clear` empties it.
2. In their `preDraw` the monkeys, robots, generators, doors, cars and lost gadgets call `transmitters_add`. It leaves out monkeys that are
   caught (`PlayerStatus::captured`) and ways to areas where no monkey is left.
3. `transmitters_publish` opens the list for the readers. They go through it with `transmitters_count` and `transmitters_get`, or
   ask for one name with `transmitters_find`.

The readers are the radar in the player's hand, the maps of the car and of the mini game, an enemy (`zak_kiz_cam`) that looks for the nearest
monkey, the player of the mini game, whom the monkeys push away, and the player in the costume of the monkey (see below). They run after the
`preDraw` of all objects, in the later parts of the same frame.

One entry can be **watched**: `transmitters_watch` chooses it, and `transmitters_getWatched` gives it as a `WatchedTarget`, an object that a camera
asks for position, direction and movement. The camera of the radar follows the monkey that was found in this way. If the entry
disappears, the object stays where it was.

`Transmitters` (one object of 0x490 bytes, made by `transmitters_create` when an area is loaded, deleted when it is left) also has the names
of the neighbouring areas that were asked about, sorted by whether there is a monkey left (`MonkeyAreas`). So the monkeys of an area are
counted once and not in every frame.

## The gadget or costume before a stage

When a stage is chosen in the travel station, `findNewEquipment` says what the player gets first, and in which tutorial area
it is practised. `giveNewEquipment` makes it the player's.

| before | the player gets | tutorial |
|---|---|---|
| `woods` | gadget 3, the Monkey Radar | `tg_rad` |
| `ciscocity` | gadget 4, the hoop | `tg_dsh` |
| `studio` | gadget 5, the slingshot | `tg_pac` |
| `halloween` | gadget 11, which the player holds while swimming | `tg_oyo` |
| `onsen` | gadget 6, the R.C. Car | `tg_yon` |
| `heaven` | gadget 7, the Sky Flyer | `tg_ton` |
| `castle`, `western`, `edotown` | costumes 1, 2, 3: knight, cowboy, ninja | `tb_kni`, `tb_cow`, `tb_nin` |
| `arabian`, `hong`, `tomo` | costumes 4, 5, 6: magician, kung-fu fighter, hero | `tb_ara`, `tb_kun`, `tb_hro` |

It happens only for the newest stage (`stage_progress`) and only until that has been entered (`stage_progress_entered`); a demo disc
does not look at these two. The costume of the monkey (7, `tb_saru`) has a rule of its own: it comes before any stage once `stage_progress` is
`round2`, as long as the player does not have it.

| Address | Name | |
|---|---|---|
| `0x00649090` | `transmitters_instance` | the object, 0 outside of areas |
| `0x00649094`, `0x00649098` | `transmitters_list`, `transmitters_count` | the finished list of the frame |
| `0x006AE7B0`, `0x006AE808` | `gadgetsOfStages`, `costumesOfStages` | the two tables above; a row with 0 ends them |

## Surprising

- The kind `TRANSMITTER_BANANA` is not for the radar but for the costume of the monkey, in which the player can knock and greet.
  While he wears it, `ApeAction_lookForSpot` shows a sign on the screen (probably `info_banana`) when one is within 20 degrees of the direction in
  which he looks; in the tutorial `tb_saru` it also has to be nearer than 300 units.
- In `gadgetsOfStages` the tutorial `tg_oyo` stands for gadget 11, but in `trainingGadgets` of
  [world_info.cpp](../../../src/game/game/world_info.cpp) for gadget 2, the net.
- `transmitters_watch` does not check whether the name is in the list.
- `Transmitters::findWatched` gets the name that it should look for, but looks for the stored one. The callers pass the same, so nobody
  notices.
- `findNewEquipment` is twice in the program; nobody calls the first copy.
