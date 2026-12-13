#include "common.h"
#include "m2c_macros.h"

s32 func_0010B1AC();
void *func_001C2230(s32, s32);
s32 func_001C2298();
s32 func_00246F88(M2C_UNK *, s32);
extern M2C_UNK D_006BEB58;

void func_0046E190(void *arg0) {
    s32 temp_s1;
    void *temp_v0;

    temp_s1 = func_00246F88(&D_006BEB58, func_001C2298());
    temp_v0 = func_001C2230(temp_s1, func_0010B1AC());
    M2C_FIELD(arg0, f32 *, 0x550) = (f32) M2C_FIELD(temp_v0, f32 *, 0x48);
    M2C_FIELD(arg0, s32 *, 0x588) = (s32) M2C_FIELD(temp_v0, s32 *, 0x60);
    M2C_FIELD(arg0, f32 *, 0x554) = (f32) M2C_FIELD(temp_v0, f32 *, 0x40);
    M2C_FIELD(arg0, f32 *, 0x558) = (f32) M2C_FIELD(temp_v0, f32 *, 0x38);
    M2C_FIELD(arg0, f32 *, 0x55C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x3C);
    M2C_FIELD(arg0, f32 *, 0x564) = (f32) M2C_FIELD(temp_v0, f32 *, 0x54);
    M2C_FIELD(arg0, f32 *, 0x568) = (f32) M2C_FIELD(temp_v0, f32 *, 0x50);
    M2C_FIELD(arg0, f32 *, 0x580) = (f32) M2C_FIELD(temp_v0, f32 *, 0x4C);
    M2C_FIELD(arg0, f32 *, 0x56C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x58);
    M2C_FIELD(arg0, f32 *, 0x570) = (f32) M2C_FIELD(temp_v0, f32 *, 0x24);
    M2C_FIELD(arg0, f32 *, 0x574) = (f32) M2C_FIELD(temp_v0, f32 *, 0x20);
    M2C_FIELD(arg0, f32 *, 0x578) = (f32) M2C_FIELD(temp_v0, f32 *, 0x28);
    M2C_FIELD(arg0, f32 *, 0x57C) = (f32) M2C_FIELD(temp_v0, f32 *, 0x2C);
    M2C_FIELD(arg0, f32 *, 0x5B4) = (f32) M2C_FIELD(temp_v0, f32 *, 0x30);
    M2C_FIELD(arg0, f32 *, 0x560) = 0.1f;
}
