#include "common.h"
#include "m2c_macros.h"
#include "mmi.h"

void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
void func_00105710(void *, int, const char *);
void func_0010A73C(void *, int);
void func_0010A744(void *, int);
void func_0010AD6C(void *, s32);
void func_0010CD14(void *);
void func_0010CD3C(s32, s32);
void func_0010D080(void *, s128);
int func_0010F894(void *);
s32 func_001651E4(void *);
void func_0016525C(void *, s32);
s32 func_00468528(void *);
extern const char D_006BD4A8[];

typedef int v4si __attribute__((vector_size(16)));
/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 xy; __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(a), "r"(b)); xy; })

/* Field roles inferred from the state transitions and vector stores. */
void func_004659F0(u8 *self) {
    u8 matrix[0x40] __attribute__((aligned(16)));
    f32 duration, one;
    s128 zw, facing;
    s128 xyPair;
    s128 zero;
    s32 mode;
    void *control;
    void *node;
    void *slot;

    mode = -1;
    if ((M2C_FIELD(self, u8 *, 0x78) == 0) && !(M2C_FIELD(self, f32 *, 0x6C) > 0.0f)) {
        mode = M2C_FIELD(self, s32 *, 0x60);
    }
    switch (mode) {
    case -1:
        break;
    case 0:
        if (EQ128((s128) M2C_FIELD(self, s128 *, 0xF0), (s128) M2C_FIELD(self, s128 *, 0x2DD0)) == 0) {
            control = self + 0x2D64;
            M2C_FIELD(self, _Bool *, 0x7B) = 0;
            func_0010A744(control, 0);
            func_0010A73C(control, 0);
            if (M2C_FIELD(self, f32 *, 0x2A74) == 0.0f) {
                func_00104434(self, 2);
            } else {
                node = self + 0xB20;
                func_00105710(matrix, func_0010F894(M2C_FIELD(self, void **, 0xE0)), D_006BD4A8);
                func_0010D080(node, M2C_FIELD(matrix, s128 *, 0x30));
                func_0010CD14(node);
                func_0010CD14(self + 0x1FC0);
                func_00104470(self, 1);
                M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
            }
        } else {
advance:
            M2C_FIELD(self, _Bool *, 0x7B) = 1;
            func_001043E8(self, func_00468528(self), 1);
        }
        break;
    case 4:
        goto advance;
    case 1:
        M2C_FIELD(self, f32 *, 0x2A7C) = 0.0f;
        M2C_FIELD(self, f32 *, 0x2A78) = 0.1f;
        M2C_FIELD(self, f32 *, 0x2A80) = (f32) (-M2C_FIELD(self, f32 *, 0x2A74) / 0.1f);
        func_0010AD6C(self + 0x150, 0);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.15f;
        break;
    case 2:
        M2C_FIELD(self, s128 *, 0xF0) = (s128) M2C_FIELD(self, s128 *, 0x2DD0);
        func_0010CD14(self + 0x2040);
        func_0010CD3C((s32)self + 0xC00, 1);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = 0.3f;
        break;
    case 3:
        slot = self + 0x4FC;
        one = 1.0f;
        xyPair = EE_ppacw(0.0f, 0.0f);
        zw = EE_ppacw(0.0f, one);
        facing = (s128)__builtin_mips5900_ppacw((v4si)zw, (v4si)xyPair);
        zero = (s128)__builtin_mips5900_ppacw((v4si)xyPair, (v4si)xyPair);
        M2C_FIELD(self, s128 *, 0x100) = facing;
        M2C_FIELD(self, s128 *, 0x130) = zero;
        if (func_001651E4(slot) != 0) {
            func_0016525C(slot, 1);
            func_0010CD14(self + 0x2140);
        }
        M2C_FIELD(self, _Bool *, 0x144) = 0;
        M2C_FIELD(self, f32 *, 0x2A7C) = one;
        duration = 0.5f;
        M2C_FIELD(self, f32 *, 0x2A78) = duration;
        M2C_FIELD(self, _Bool *, 0x7B) = 1;
        M2C_FIELD(self, f32 *, 0x2A80) = (f32) ((one - M2C_FIELD(self, f32 *, 0x2A74)) / duration);
        func_0010AD6C(self + 0x150, 1);
        func_00104470(self, 1);
        M2C_FIELD(self, f32 *, 0x6C) = duration;
        break;
    }
}
