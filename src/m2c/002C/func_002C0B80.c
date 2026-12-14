#include "common.h"
#include "m2c_macros.h"
void *_Znwj(M2C_UNK);
void func_0020AE70(void *, void *, u32, int, int);
void func_002C0C1C();
extern s32 D_006B04F8;
extern s32 D_006F9B38;

void *func_002C0B80(s32 arg0, void *arg1, s32 arg2) {
    void *temp_v0;

    temp_v0 = _Znwj(0xC0);
    func_0020AE70(temp_v0, &D_006F9B38, 0xC0, arg0, 4);
    M2C_FIELD(temp_v0, M2C_UNK **, 0) = &D_006B04F8;
    func_002C0C1C(temp_v0 + 0x80);
    M2C_FIELD(temp_v0, s32 *, 0xB0) = arg2;
    M2C_FIELD(temp_v0, s128 *, 0x60) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(temp_v0, s32 *, 0xBC) = 0x80000000;
    M2C_FIELD(temp_v0, s128 *, 0x70) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    return temp_v0;
}
