#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
void func_0020AE70(void *, void *, u32, void *, int);
s32 func_0037662C();
extern s32 D_006B4F30;
extern s32 D_007182C0;

void *func_00376720(void *arg0) {
    void *temp_v0;

    temp_v0 = _Znwj(0xB0);
    func_0020AE70(temp_v0, &D_007182C0, 0xB0, arg0 + 0x20, 5);
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg0, s128 *, 0);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B4F30;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg0, s128 *, 0x10);
    M2C_FIELD(temp_v0, s128 *, 0x80) = (s128) M2C_FIELD(arg0, s128 *, 0x20);
    M2C_FIELD(temp_v0, s128 *, 0x90) = (s128) M2C_FIELD(arg0, s128 *, 0x30);
    func_0037662C(temp_v0 + 0xA0, temp_v0);
    M2C_FIELD(temp_v0, s32 *, 0xA4) = 0;
    M2C_FIELD(temp_v0, s32 *, 0xA8) = 0;
    return temp_v0;
}
