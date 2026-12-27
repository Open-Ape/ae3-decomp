#include "common.h"
#include "m2c_macros.h"

/* Takes an empty record for a piece of texture memory from the store of 512. */
void *I3dRender_takeVramBlock(void *arg0) {
    s32 temp_t7_2;
    void *temp_t7;

    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x70A0) - 1;
    M2C_FIELD(arg0, s32 *, 0x70A0) = temp_t7_2;
    temp_t7 = M2C_FIELD(((temp_t7_2 * 4) + arg0), void **, 0x689C);
    M2C_FIELD(temp_t7, s32 *, 0x20) = 0;
    M2C_FIELD(temp_t7, s32 *, 0x24) = 0;
    M2C_FIELD(temp_t7, s32 *, 0x28) = 0;
    M2C_FIELD(temp_t7, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_t7, s32 *, 0x30) = 0;
    return temp_t7;
}
