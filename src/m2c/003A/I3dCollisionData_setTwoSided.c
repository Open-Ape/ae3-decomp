#include "common.h"
#include "m2c_macros.h"

/* Sets whether queries also hit the back faces of triangles, and returns the old setting; called before each query. */
s32 I3dCollisionData_setTwoSided(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x12) ^ 1;
    M2C_FIELD(arg0, u8 *, 0x12) = (u8) ((arg1 & 0xFF) != 0);
    return temp_v0 == 0;
}
