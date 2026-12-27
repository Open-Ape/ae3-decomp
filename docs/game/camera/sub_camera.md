# The camera of a picture in the stage

Sources: [sub_camera.h](../../../include/game/camera/sub_camera.h), [sub_camera.cpp](../../../src/game/camera/sub_camera.cpp).

`SubCamera` is the camera that belongs to a `SubCameraEntity`, an object of the stage whose picture is shown on a texture. `SubCamera_create` makes it and adds it to the list of all cameras; the object then writes eye, target and up direction into it. The eye stays there. The target is written again in `SubCameraEntity_preDraw`: the position of the first object of the list "target" that exists, otherwise a fixed point 50 in front of the camera. The table of virtual functions is at 0x006AF900.

The header also has the base class `Camera`, as far as it is needed here. In every frame all cameras do their `step`, and the one in use (`cameras_getCurrent`) gives the picture.

`SubCamera::step` does nothing unless this camera is the one in use. Two debug functions can choose any camera of the list: the menu of the cameras (`cameraMenu_openList`, `cameraMenu_updateList`), and `debugCamera_step`, with which L2 and L1 of the second controller go to the next and the previous one. The second does not work in the finished game: `CameraSceneProcess_step` leaves it out while `game_buildKind` is 2, and `game_setVersion` sets that at the start. A script could do it by name (`boss_switchCamera`); it is not known that one does. Then the second controller flies it around:

| Input | Effect in each frame |
|---|---|
| left stick | 2 units over the ground; how far it is pushed does not matter |
| R1, R2 | 2.5 units up, down |
| right stick | turns by up to 2 degrees to the sides, 1.5 up and down |

The object still writes the target, so what the right stick does probably does not last.

The file is small: two functions, and three inline ones of the class. Its constants lie in front of the text "top level" with which those of `subtitle` begin, and its table of virtual functions lies in front of those of `subtitle`; so it was a file of its own.
