#include "common.h"
#include "m2c_macros.h"

void func_0041A3B0(void *);                      /* extern */
extern M2C_UNK D_006AD4A0;

void func_001DB960(void *arg0) {
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 0x18) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s32 *, 0) = (s32) &D_006AD4A0;
    func_0041A3B0(arg0);
}
