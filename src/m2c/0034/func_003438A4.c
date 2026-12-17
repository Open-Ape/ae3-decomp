#include "common.h"
#include "m2c_macros.h"
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

void func_00343F70(void *);
void func_00344798(void *);
void *func_00344D90(void *);
void func_00355934(void *, v4si);
f32 func_0044C3A8(v4sf);
u128 func_0047DACC(u128, f32);

void func_003438A4(void *self, s32 value, void *source)
{
    u8 mode = value & 0xFF;
    if (M2C_FIELD(self, u8 *, 0x47D) != mode) {
        if (mode) {
            func_00344798(self);
            M2C_FIELD(self, s32 *, 0x204) = 0;
            M2C_FIELD(self, s128 *, 0x210) = 0;
            M2C_FIELD(self, s32 *, 0x200) = 0;
            M2C_FIELD(self, s128 *, 0x230) = 0;
            M2C_FIELD(self, s128 *, 0x220) = 0;
            M2C_FIELD(M2C_FIELD(func_00344D90(self), void **, 8), s8 *, 0x2B0) = 0;
        } else {
            M2C_FIELD(M2C_FIELD(self, void **, 4), f32 *, 0x24) = 0.75f;
        }
        if (source) {
            s128 input = M2C_FIELD(source, s128 *, 0x30);
            s128 flat = func_0047DACC(input, 0.0f);
            f32 angle;
            M2C_FIELD(self, s128 *, 0x20) = flat;
            M2C_FIELD(self, s128 *, 0x40) = flat;
            M2C_FIELD(self, s128 *, 0x30) = flat;
            M2C_FIELD(self, f32 *, 0x14) = 0.0f;
            M2C_FIELD(self, f32 *, 0x10) = 0.0f;
            angle = M2C_FIELD(self, f32 *, 0x64) = M2C_FIELD(self, f32 *, 0x5C) = func_0044C3A8((v4sf)input);
            M2C_FIELD(self, f32 *, 0x60) = angle;
            M2C_FIELD(self, f32 *, 0x54) = 0.0f;
            M2C_FIELD(self, f32 *, 0x50) = 0.0f;
            func_00355934((u8 *)self + 0xE0, (v4si)M2C_FIELD(source, s128 *, 0x20));
        }
    }
    func_00343F70(self);
    M2C_FIELD(self, u8 *, 0x47D) = mode;
}
