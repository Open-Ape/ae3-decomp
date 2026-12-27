# Cameras

A stage has many cameras at the same time, each with a name; one of them is in use and gives the view. The sources are in
`src/game/camera/`, the types in `include/game/camera/`.

## How cameras work

`Camera` ([camera.h](../../include/game/camera/camera.h)) is the base class: `eye` (where it stands), `lookAt` (the point in the middle
of the picture), `roll`, `fieldOfView` (60 degrees at first). In every frame

1. all cameras calculate where they stand (`Camera::update`, called by `cameras_step`),
2. the one in use gives the view. For some seconds after a change it is mixed with the view of the camera before. The change is
   `cameras_changeByName` with the name of the new one and a time; 0 changes at once,
3. the view goes to the renderer (`cameras_update`).

The list of cameras is at 0x00647A78, the one in use at 0x00647A84.

| Camera | Class | Source |
|---|---|---|
| the one that follows the player | `FollowCamera` ([follow_camera.h](../../include/game/camera/follow_camera.h)) | 0x0031C628 to 0x00321974, not joined yet |
| `debug_camera` | `DebugCamera` | `debug_camera.cpp` |
| the camera of the mini game "Mesal Gear Solid" | `MGSCamera` | `player_camera.cpp` |
| cameras of the boss fights | | file `bosses/camera` |

## Other settings for a place: area cameras

`area_camera.cpp`. An area camera is not a camera of its own. It is a box in the stage in which the camera that follows the player gets
other settings.

- The box is a place in the file of the stage whose name begins with `camparam`. The row of the same name in **MainCameraParam.exdb** has
  the settings; the row `camparam_default` has the normal ones. To change the camera of a place, change its row. The names of the
  columns are those of `CameraSettings`: distance and height, the times in which the camera follows (`orbit_...`), looking down at cliffs
  (`lkdown_...`), moving aside (`widen_side`).
- `AreaCameraEntity` is made with the player. It collects the boxes in `areaCameras` (0x00697060) and enters a request of priority 200
  into the player's camera. In every frame it enters the boxes for hit tests; `onTouch` notes the box in which the player is
  (`areaCameras_current`, 0x0069706C), and the camera asks the request and takes the settings (`AreaCameraRequest_apply`).
- States of the player and gadgets have requests with a higher priority; they win.
- Where boxes overlap, the one that is touched last counts.

## The camera of "Mesal Gear Solid"

`player_camera.cpp`, [player_camera.h](../../include/game/camera/player_camera.h). `MGSCamera` has a list of named views (`MGSCameraView`)
sorted by priority, and goes to the first one that is active: at once, or a part of the way in each frame (`MGSCameraChange`).

- The states of the mini game's player start and end views by their name (`mgsCamera_startView`, `mgsCamera_endView`). `NormalCamera` is
  always active and has the last place in the list. The table of the views is at the top of the header.
- `MGSCameraZone`: a box of the stage (its name begins with `mgs` and contains `cam`) with a path and two lines. While the player is in
  it, the eye and the point it looks at go along these lines as he goes along the path.
- Walls: `NormalCamera` rises over a wall that is in the way; all views go in front of a wall that is wider than 5 units.
- Explosions shake it (`mgsCamera_shake`): 2.5 degrees, less from 50 units on, and 0.88 times as much in each frame.

## For the developers: the debug camera and the camera menu

`debug_camera.cpp`, [debug_camera.h](../../include/game/camera/debug_camera.h).

- `DebugCamera` takes over the view of the camera before it and then flies through the stage with the second controller: the sticks, R1
  and R2 for the height, L3 and R3 to roll.
- L1 and L2 of the second controller go through all cameras. For 300 frames the name, position and angles of the new one are shown.
  In the released game neither this nor the flying camera works: `game_setVersion` sets `game_buildKind` (0x00635470) to 2
  at the start, and with 2 both are left out.
- The menu "camera adjustment" (`cameraMenu_open`) has a list of the cameras, a list of the area cameras with 16 sliders for their
  settings, and a switch that shows the lines along which the area cameras look for walls. Its texts are Japanese in all versions.
  Nothing in the released game opens it.

## Surprises

- The columns `orbit_spd_...` are called speeds in the menu, but they are times: a larger number turns more slowly.
- `MGSCamera_removeView` reads a view that it has just freed. Nothing calls it.
- `mgsCamera_keepOutOfWalls` looks at the normal of the first wall where it should take that of the second.
- Each `MGSCameraZone` also makes a view of its own that nobody starts.
