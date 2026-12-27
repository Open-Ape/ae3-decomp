#include "common.h"
#include "m2c_macros.h"
typedef int v4si __attribute__((vector_size(16)));
typedef float v4sf __attribute__((vector_size(16)));

void PlayerBody_clearInput(void *);
void PlayerBody_closeGadgetSelect(void *);
void *PlayerBody_getMotion(void *);
void Heading_set(void *, v4si);
f32 simd_getY(v4sf);
u128 Vector_withHeight(u128, f32);

void PlayerBody_setControlled(void *self, s32 value, void *source)
{
    u8 mode = value & 0xFF;
    if (M2C_FIELD(self, u8 *, 0x47D) != mode) {
        if (mode) {
            PlayerBody_closeGadgetSelect(self);
            M2C_FIELD(self, s32 *, 0x204) = 0;
            M2C_FIELD(self, s128 *, 0x210) = 0;
            M2C_FIELD(self, s32 *, 0x200) = 0;
            M2C_FIELD(self, s128 *, 0x230) = 0;
            M2C_FIELD(self, s128 *, 0x220) = 0;
            M2C_FIELD(M2C_FIELD(PlayerBody_getMotion(self), void **, 8), s8 *, 0x2B0) = 0;
        } else {
            M2C_FIELD(M2C_FIELD(self, void **, 4), f32 *, 0x24) = 0.75f;
        }
        if (source) {
            s128 input = M2C_FIELD(source, s128 *, 0x30);
            s128 flat = Vector_withHeight(input, 0.0f);
            f32 angle;
            M2C_FIELD(self, s128 *, 0x20) = flat;
            M2C_FIELD(self, s128 *, 0x40) = flat;
            M2C_FIELD(self, s128 *, 0x30) = flat;
            M2C_FIELD(self, f32 *, 0x14) = 0.0f;
            M2C_FIELD(self, f32 *, 0x10) = 0.0f;
            angle = M2C_FIELD(self, f32 *, 0x64) = M2C_FIELD(self, f32 *, 0x5C) = simd_getY((v4sf)input);
            M2C_FIELD(self, f32 *, 0x60) = angle;
            M2C_FIELD(self, f32 *, 0x54) = 0.0f;
            M2C_FIELD(self, f32 *, 0x50) = 0.0f;
            Heading_set((u8 *)self + 0xE0, (v4si)M2C_FIELD(source, s128 *, 0x20));
        }
    }
    PlayerBody_clearInput(self);
    M2C_FIELD(self, u8 *, 0x47D) = mode;
}
