#include "common.h"
#include "m2c_macros.h"

extern s32 D_00647A60;

void EntityHandle_construct_base(void *arg0, void *arg1) {
    M2C_FIELD(arg0, void **, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = (s32) D_00647A60;
    M2C_FIELD(arg1, s32 *, 0x54) = (s32) (M2C_FIELD(arg1, s32 *, 0x54) + 1);
}
