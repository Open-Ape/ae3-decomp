#include "common.h"
#include "m2c_macros.h"
int cameras_getCurrent();
s32 radarCamera_find();

/* Time in seconds for changing to or from the limited camera: 0 while the camera named monkey_camera is shown,
 * otherwise the given time. */
f32 limitCamera_getBlendTime(f32 fparg0) {
    s32 id = cameras_getCurrent();
    if (id == radarCamera_find()) return 0.0f;
    return fparg0;
}
