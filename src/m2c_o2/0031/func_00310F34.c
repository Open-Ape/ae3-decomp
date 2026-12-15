#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);                               /* extern */
extern M2C_UNK D_006B1080;

void *func_00310F34(s32 arg0, void *arg1) {
    void *temp_v0;

    temp_v0 = _Znwj(0x40);
    M2C_FIELD(temp_v0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, f32 *, 0x30) = (f32) M2C_FIELD(arg1, f32 *, 0x20);
    /* matching device: reserve t6 across this operation */
    __asm__ volatile ("" ::: "$14");
    M2C_FIELD(temp_v0, s32 *, 4) = arg0;
    M2C_FIELD(temp_v0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B1080;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    M2C_FIELD(temp_v0, s32 *, 8) = 0;
    return temp_v0;
}
