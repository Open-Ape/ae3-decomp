# Pictures of the screen, and the sensors of the models

Sources: [screen_shot.h](../../../include/game/screen/screen_shot.h), [screen_shot.cpp](../../../src/game/screen/screen_shot.cpp), [FineShot_takeNext.cpp](../../../src/game/screen/screen_shot/FineShot_takeNext.cpp).

The original file has two halves that do not belong together. The second one is by far the more important.

## Pictures

`screenShot_save` writes the picture that was drawn last to a file. It is called when a button of the second controller is pressed (`debug_saveScreenShot`), and for each frame of a recorded scene (`playDemo_captureFrame`). It is a tool of the developers.

- The file has a head of 12 bytes (`ShotHeader`: width, height, height divided by width) and then three bytes for each pixel.
- Without a name it is `capture/`, a name from the preferences, month, day, hour, minute, second, and the ending `lrs`.
- When there is not enough free memory for the whole picture, it is read back in four strips.
- `FineShot` makes a picture of four times the width and height (ending `hrs`): 16 frames, each moved by a quarter of a pixel (`screen_setOffset`), all in one file. No caller of `fineShot_start` and `fineShot_update` was found.

## Sensors

| Class | What it is |
|---|---|
| `Sensor` | one volume of a model: a name, the bone it moves with, the groups it is in. `BoxSensor`, `SphereSensor`, `CylinderSensor` |
| `SensorSet` | all sensors of one model, made by `Model_getShapes` on the first use |
| `CollisionDetector` | all volumes of the present frame in a tree; one object, `theCollisionDetector` (0x0064AE00) |
| `FoundObjects` | the answer to a search: objects, and the number of the sensor of each |

1. When a model is loaded, `ShapeFiles_applyNumberTo` adds the sensors that its shape file names (`<sensor prim="sphere" damage="true">`, read by `ShapeFileReader_onStartTag`).
2. In each frame the list is emptied (`collision_clear`). In preDraw an object calls `SensorSet_submit`, or `collision_addSphere` and its two sisters for a volume without a model.
3. `collision_buildTree` builds the tree.
4. In interact other objects search in it with a point, a sphere, a line or a capsule, and a mask of groups.

The groups are the attributes of the shape file: `touch` 1, `drag` 2, `damage` 4, `getyou` 8, `solid` 16.

## What is surprising

- The cylinder of the shape file is entered as a capsule, so it is longer by its radius at both ends.
- The radius of a sphere does not grow with the model.
- `SensorSet_draw` shows only boxes; for the two other kinds the function is empty.
- `BoxSensor_draw` writes the first bone into a sensor whose bone does not exist. So a sensor can move differently once it was shown.
