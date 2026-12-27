#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();

/* Frees a laser line. */
void LaserSight_delete(s32 arg0) {
    if (arg0 != 0) {
        operator_delete(arg0);
    }
}
