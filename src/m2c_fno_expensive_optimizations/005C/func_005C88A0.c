/* matching device: -fno-expensive-optimizations preserves the instruction order. */
#include "common.h"
#include "m2c_macros.h"

void func_0023C3D8();
void func_0037A450(void *, f32, f32);
void func_005C8B88(void *);
void func_005C8DA4(void *);
extern const f32 D_00635488;

/* matching device: use the EE floating-point maximum instruction. */
static inline f32 maxFloat(f32 a, f32 b)
{
    f32 result;
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

void func_005C88A0(void *self)
{
    s32 state = M2C_FIELD(self, s32 *, 0x2BC);
    s32 source = M2C_FIELD(M2C_FIELD(self, void **, 0x26C), s32 *, 0xFC);

    switch (state) {
    case 2:
        func_005C8B88(self);
        break;

    case 3:
        if (M2C_FIELD(self, u8 *, 0x2B9) != 0) {
            func_005C8DA4(self);
            M2C_FIELD(self, f32 *, 0x2C0) = M2C_FIELD(self, f32 *, 0x124);
            M2C_FIELD(self, f32 *, 0x2B4) = -0.1f;
            void *pos = self + 0x270;
            if (M2C_FIELD(self, u8 *, 0x254))
                pos = self + 0x290;
            func_0023C3D8(source, pos);
            M2C_FIELD(self, f32 *, 0x3B8) = 0.0f;
            M2C_FIELD(self, f32 *, 0x3B4) = 0.0f;
            M2C_FIELD(self, s32 *, 0x2BC) = 4;
            f32 time = M2C_FIELD(self, f32 *, 0x3B8);
            func_0037A450(self + 0x340, time, time);
        }
        break;

    case 4:
        M2C_FIELD(self, f32 *, 0x2C0) = maxFloat(M2C_FIELD(self, f32 *, 0x2C0) - D_00635488, 0.0f);
        M2C_FIELD(self, f32 *, 0x3B8) += D_00635488;
        func_0037A450(self + 0x340, M2C_FIELD(self, f32 *, 0x3B4), 0.0f);
        if (M2C_FIELD(self, f32 *, 0x3B8) > 1.0f) {
            M2C_FIELD(self, s32 *, 0x2BC) = 2;
        }
        break;
    }
}
