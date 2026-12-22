#include "common.h"
#include "m2c_macros.h"

void *func_0054286C(void *, s32);                   /* extern */
extern void *D_00692720;

void func_002BD378(s32 arg0, s32 arg1) {
    void *temp_s0;
    void *temp_v0;

    temp_s0 = D_00692720;
    if (temp_s0 != NULL) {
        temp_v0 = func_0054286C(temp_s0, arg0);
        if (temp_v0 != NULL) {
            M2C_FIELD(temp_s0, s32 *, 0x134) = arg1;
            M2C_FIELD(temp_s0, s32 *, 0x138) = 0;
            M2C_FIELD(temp_v0, u16 *, 0x72) = (u16) (M2C_FIELD(temp_v0, u16 *, 0x72) | 1);
        }
    }
}
