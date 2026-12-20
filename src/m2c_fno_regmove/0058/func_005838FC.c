/* matching device: -fno-regmove preserves the initial load and store order. */
#include "common.h"
#include "m2c_macros.h"
extern f32 D_0070A50C, D_0070A508;
s32 func_00356DBC(void *, s32);
extern s32 D_006B1DC8;
extern s128 D_0070A230;
extern const s32 D_0070A240[2];

/* The low byte selects both the subobject mode and the initial float at +0x68. */
void func_005838FC(void *self, void *source, s32 flags)
{
    s32 flag = flags & 0xFF;
    M2C_FIELD(self, s128 *, 0x10) = D_0070A230;
    M2C_FIELD(self, s32 **, 0) = &D_006B1DC8;
    M2C_FIELD(self, s32 *, 0x20) = M2C_FIELD(source, s32 *, 4);
    M2C_FIELD(self, void **, 0x2C) = source;
    M2C_FIELD(self, s32 *, 0x30) = D_0070A240[0];
    M2C_FIELD(self, s32 *, 0x34) = D_0070A240[1];
    M2C_FIELD(self, s32 *, 0x24) = 0;
    M2C_FIELD(self, s8 *, 0x28) = 0;
    M2C_FIELD(self, s8 *, 0x29) = 0;
    M2C_FIELD(self, s8 *, 0x2A) = 0;
    func_00356DBC(self + 0x38, flag == 0 ? 5 : 1);
    M2C_FIELD(self, s8 *, 0x54) = flag;
    M2C_FIELD(self, s8 *, 0x55) = 0;
    M2C_FIELD(self, s32 *, 0x58) = 0;
    M2C_FIELD(self, s32 *, 0x5C) = 0;
    M2C_FIELD(self, s32 *, 0x60) = 0;
    M2C_FIELD(self, s32 *, 0x64) = 0;
    f32 *value = (f32 *)(self + 0x68);
    *value = flag ? D_0070A50C : D_0070A508;
    M2C_FIELD(self, s32 *, 0x6C) = 0;
}
