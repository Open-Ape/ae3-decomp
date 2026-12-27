#include "m2c_ee_packed.h"

#define RETURN_ORIGIN(name) \
s128 name(void) { \
    return m2c_ee_vec4_bits(0, 0, 0, 1); \
}

RETURN_ORIGIN(enemy_Camera_LookTarget_getPosition)
RETURN_ORIGIN(DemoLauncherCameraTarget_getDirection)
RETURN_ORIGIN(DemoLauncherCameraTarget_getMovement)
RETURN_ORIGIN(BarCameraTarget_getDirection)
RETURN_ORIGIN(BarCameraTarget_getMovement)
RETURN_ORIGIN(RangeCameraTarget_getDirection)
RETURN_ORIGIN(RangeCameraTarget_getMovement)
