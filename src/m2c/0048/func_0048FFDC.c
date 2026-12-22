#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1AC();                                /* extern */
void *func_001C3AF4();                      /* extern */
s32 func_001C3B5C();                                /* extern */
s32 func_00246F88();                  /* extern */
extern M2C_UNK D_006C3380;

void func_0048FFDC(s128 *arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = func_00246F88(&D_006C3380, func_001C3B5C());
    temp_v0 = func_001C3AF4(temp_s1, func_0010B1AC());
    M2C_FIELD(arg0, f32 *, 0x168) = (f32) M2C_FIELD(temp_v0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x16C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0x170) = (f32) M2C_FIELD(temp_v0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 0x178) = (f32) M2C_FIELD(temp_v0, f32 *, 0x78);
    M2C_FIELD(arg0, f32 *, 0x174) = (f32) M2C_FIELD(temp_v0, f32 *, 0x74);
    M2C_FIELD(arg0, f32 *, 0x17C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x70);
    M2C_FIELD(arg0, f32 *, 0x180) = (f32) M2C_FIELD(temp_v0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x184) = (f32) M2C_FIELD(temp_v0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x188) = (f32) M2C_FIELD(temp_v0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x190) = (f32) M2C_FIELD(temp_v0, f32 *, 0x8C);
    M2C_FIELD(arg0, f32 *, 0x18C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x158) = (f32) M2C_FIELD(temp_v0, f32 *, 0x34);
    M2C_FIELD(arg0, f32 *, 0x194) = (f32) M2C_FIELD(temp_v0, f32 *, 0x84);
    M2C_FIELD(arg0, f32 *, 0x198) = (f32) M2C_FIELD(temp_v0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x19C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x1A0) = (f32) M2C_FIELD(temp_v0, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x1A4) = (f32) M2C_FIELD(temp_v0, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x164) = (f32) M2C_FIELD(temp_v0, f32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0x1A8) = (f32) M2C_FIELD(temp_v0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x1AC) = (f32) M2C_FIELD(temp_v0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x1B0) = (f32) M2C_FIELD(temp_v0, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x1B4) = (f32) M2C_FIELD(temp_v0, f32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x1B8) = (f32) M2C_FIELD(temp_v0, f32 *, 0x80);
}
