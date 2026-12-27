#include "common.h"
#include "m2c_macros.h"

int monkey_RouteAmbushProcess_updateStep(s32, s32, s32, s32);

/* Runs the current step of the route action !ambush. */
int monkey_RouteAmbushProcess_update(s32 arg0, s32 arg1) {
    return monkey_RouteAmbushProcess_updateStep(arg0 + 8, arg0, arg0 + 0x10, arg1);
}
