#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
s32 *getGameValues(void);
s32 getAreaValues();
s32 Variables_getNumber();
void ButtonEntity_construct();

void *ButtonEntity_create(void *arg0) {
    u8 temp_v0;
    u8 temp_v0_2;
    void *temp_v0_3;
    void *var_s0;
    void *var_s1;

    var_s1 = arg0;
    if (M2C_FIELD(arg0, u8 *, 0x135) != 0) {
        temp_v0 = Variables_getNumber(getAreaValues(), var_s1 + 0x20) & 0xFF;
        M2C_FIELD(var_s1, u8 *, 0xC0) = temp_v0;
        if (temp_v0 != 0) {
            M2C_FIELD(var_s1, s32 *, 0x138) = (s32) (M2C_FIELD(var_s1, s32 *, 0x138) + 1);
        }
    }
    if (M2C_FIELD(var_s1, u8 *, 0x1B0) != 0) {
        temp_v0_2 = Variables_getNumber(getGameValues(), var_s1 + 0x20) & 0xFF;
        M2C_FIELD(var_s1, u8 *, 0xC0) = temp_v0_2;
        if (temp_v0_2 != 0) {
            M2C_FIELD(var_s1, s32 *, 0x138) = (s32) (M2C_FIELD(var_s1, s32 *, 0x138) + 1);
        }
    }
    temp_v0_3 = _Znwj(0x730);
    var_s0 = temp_v0_3;
    ButtonEntity_construct(temp_v0_3, var_s1);
    return var_s0;
}
