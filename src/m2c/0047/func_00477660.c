#include "common.h"
#include "m2c_macros.h"

void *func_001C2A68();                  /* extern */
s32 func_001C2AD0();                                /* extern */
s32 func_00246F88();                  /* extern */
extern M2C_UNK D_006C03D0;

void func_00477660(M2C_UNK *arg0) {
    void *temp_v0;

    temp_v0 = func_001C2A68(func_00246F88(&D_006C03D0, func_001C2AD0()), 0);
    M2C_FIELD(arg0, f32 *, 0x2F4) = (f32) M2C_FIELD(temp_v0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x2F8) = (f32) M2C_FIELD(temp_v0, f32 *, 0x8C);
    M2C_FIELD(arg0, f32 *, 0x2FC) = (f32) M2C_FIELD(temp_v0, f32 *, 0x7C);
    M2C_FIELD(arg0, f32 *, 0x300) = (f32) M2C_FIELD(temp_v0, f32 *, 0x80);
    M2C_FIELD(arg0, f32 *, 0x304) = (f32) M2C_FIELD(temp_v0, f32 *, 0x5C);
    M2C_FIELD(arg0, f32 *, 0x308) = (f32) M2C_FIELD(temp_v0, f32 *, 0x68);
    M2C_FIELD(arg0, f32 *, 0x30C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x310) = (f32) M2C_FIELD(temp_v0, f32 *, 0x48);
    M2C_FIELD(arg0, f32 *, 0x314) = (f32) M2C_FIELD(temp_v0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x318) = (f32) M2C_FIELD(temp_v0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 0x31C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x44);
    M2C_FIELD(arg0, f32 *, 0x320) = (f32) M2C_FIELD(temp_v0, f32 *, 0x60);
    M2C_FIELD(arg0, f32 *, 0x324) = (f32) M2C_FIELD(temp_v0, f32 *, 0x64);
    M2C_FIELD(arg0, f32 *, 0x328) = (f32) M2C_FIELD(temp_v0, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x32C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x334) = (f32) M2C_FIELD(temp_v0, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x330) = (f32) M2C_FIELD(temp_v0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x338) = (f32) M2C_FIELD(temp_v0, f32 *, 0x24);
    M2C_FIELD(arg0, s32 *, 0x34C) = (s32) M2C_FIELD(temp_v0, s32 *, 0x98);
    M2C_FIELD(arg0, f32 *, 0x33C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x3C);
    M2C_FIELD(arg0, s32 *, 0x350) = (s32) M2C_FIELD(temp_v0, s32 *, 0x94);
    M2C_FIELD(arg0, f32 *, 0x340) = (f32) M2C_FIELD(temp_v0, f32 *, 0x84);
    M2C_FIELD(arg0, s32 *, 0x354) = (s32) M2C_FIELD(temp_v0, s32 *, 0x90);
    M2C_FIELD(arg0, f32 *, 0x344) = (f32) M2C_FIELD(temp_v0, f32 *, 0x88);
    M2C_FIELD(arg0, f32 *, 0x348) = (f32) M2C_FIELD(temp_v0, f32 *, 0x78);
}
