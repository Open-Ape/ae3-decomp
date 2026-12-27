#include "common.h"
#include "m2c_macros.h"

s32 cameras_find();
M2C_UNK cameras_change(s32, M2C_UNK, f32);

/* Changes to the camera with the given name within the given seconds; does nothing if there is no such camera. */
void cameras_changeByName(void *arg0, s32 arg1, f32 fparg0) {
    s32 temp_v0;

    temp_v0 = cameras_find(arg0);
    if (temp_v0 != 0) {
        cameras_change(temp_v0, 0, fparg0);
    }
}
