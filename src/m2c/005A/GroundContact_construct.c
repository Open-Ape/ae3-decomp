#include "common.h"
#include "m2c_macros.h"

void GroundContact_construct(void *arg0) {
    s128 temp_t7;

    temp_t7 = 0;
    M2C_FIELD(arg0, s128 *, 0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x20) = temp_t7;
    M2C_FIELD(arg0, s32 *, 0x30) = 0;
    M2C_FIELD(arg0, s32 *, 0x34) = 0;
    M2C_FIELD(arg0, s32 *, 0x38) = 0;
    M2C_FIELD(arg0, s32 *, 0x3C) = 0;
    M2C_FIELD(arg0, s32 *, 0x40) = 0;
    M2C_FIELD(arg0, s32 *, 0x44) = 0;
}
