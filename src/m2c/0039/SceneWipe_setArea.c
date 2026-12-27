#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK wipe_area;

void SceneWipe_setArea(s32 arg0, s128 *arg1) {
    s128 *d = (s128 *)&wipe_area;
    d[0] = arg1[0];
    d[1] = arg1[1];
    wipe_reset();
}
