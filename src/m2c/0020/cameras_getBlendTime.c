#include "common.h"

extern f32 D_00647AB0;

/* Seconds until the blend from the last camera to the current one is over, 0 if no blend runs. */
f32 cameras_getBlendTime(void) {
    return D_00647AB0;
}
