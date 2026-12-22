#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A63C();                      /* extern */
M2C_UNK func_00208A44();                      /* extern */
M2C_UNK func_0020C2D0();              /* extern */
extern M2C_UNK D_006ADE10;

void func_004DDF20(void *arg0, void *arg1) {
    M2C_FIELD(arg0, s8 *, 4) = 0;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006ADE10;
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(arg1, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x20) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    M2C_FIELD(arg0, s128 *, 0x30) = (s128) M2C_FIELD(arg1, s128 *, 0x20);
    M2C_FIELD(arg0, s128 *, 0x40) = (s128) M2C_FIELD(arg1, s128 *, 0x30);
    M2C_FIELD(arg0, s128 *, 0x50) = (s128) M2C_FIELD(arg1, s128 *, 0x40);
    func_0020C2D0(arg0 + 0x60, arg0);
    func_0015A63C(arg0 + 0x64);
    M2C_FIELD(arg0, s32 *, 0x68) = 0;
    M2C_FIELD(arg0, s32 *, 0x6C) = 1;
    M2C_FIELD(arg0, s8 *, 0x70) = 0;
    func_00208A44(arg0 + 0x74);
}
