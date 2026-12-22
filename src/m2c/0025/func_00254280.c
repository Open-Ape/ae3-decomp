#include "common.h"
#include "m2c_macros.h"

s32 func_003BAF98();                /* extern */
extern s32 D_0064942C;
extern s32 (*D_006AF100)(void *, s32);
extern s32 (*D_006AF178)(void *, s32);

void func_00254280(void *arg0) {
    void *temp_t7;

    temp_t7 = M2C_FIELD(arg0, void **, 0);
    M2C_FIELD(temp_t7, s128 *, 0x40) = (s128) M2C_FIELD(temp_t7, s128 *, 0x80);
    M2C_FIELD(temp_t7, s128 *, 0x50) = (s128) M2C_FIELD(temp_t7, s128 *, 0x90);
    M2C_FIELD(temp_t7, s128 *, 0x60) = (s128) M2C_FIELD(temp_t7, s128 *, 0xA0);
    M2C_FIELD(temp_t7, s128 *, 0x70) = (s128) M2C_FIELD(temp_t7, s128 *, 0xB0);
    M2C_FIELD(arg0, s32 *, 4) = func_003BAF98(D_0064942C, temp_t7, temp_t7 + 0x40);
}
