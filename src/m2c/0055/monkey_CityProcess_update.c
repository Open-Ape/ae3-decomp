#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C Puppet_markMatrixByName(void *, const struct Name *);
int monkey_CityProcess_updateStep(s32, s32, s32, s32);

/* Runs the current step of the city monkey each frame, with the stop wishes as flags. */
int monkey_CityProcess_update(s32 arg0, s32 arg1) {
    return monkey_CityProcess_updateStep(arg0 + 0x10, arg0, arg0 + 0x18, arg1);
}
