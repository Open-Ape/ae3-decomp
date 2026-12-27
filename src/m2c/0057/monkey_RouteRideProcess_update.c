#include "common.h"
#include "m2c_macros.h"

int monkey_RouteRideProcess_updateStep(s32, s32, s32, s32);

/* Runs the current step of the route action !ride. */
int monkey_RouteRideProcess_update(s32 arg0, s32 arg1) {
    return monkey_RouteRideProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
