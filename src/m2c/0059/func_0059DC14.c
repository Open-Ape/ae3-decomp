#include "common.h"
#include "m2c_macros.h"

typedef float Vec __attribute__((vector_size(16)));

void func_00335818(u8 *, u128, f32);
s32 func_00343800(void *);
f32 func_00350108(void);
f32 func_0044C3A8(Vec);
u128 func_0047DACC(u128, f32);
extern void *D_00697208;

/* The pointer at +0x20 owns the reset fields. The second input selects a scale. */
void func_0059DC14(void *self, s32 mode)
{
    f32 zero = 0.0f;
    f32 height;
    f32 value;
    f32 scale;
    u128 vector;
    u8 *body;

    body = M2C_FIELD(self, u8 **, 0x20);
    M2C_FIELD(body, f32 *, 0xBC) = zero;
    M2C_FIELD(body, f32 *, 0xC4) = zero;
    M2C_FIELD(body, f32 *, 0xC0) = zero;
    M2C_FIELD(body, f32 *, 0xB4) = zero;
    M2C_FIELD(body, f32 *, 0xB0) = zero;
    u128 input = M2C_FIELD(self, u128 *, 0x30);
    scale = 1.0f;

    if (mode >= 2) {
        scale = 0.4f;
        if (mode != 2) {
            scale = zero;
        }
    }

    func_00335818(D_00697208, input, scale);
    value = 1.25f;
    if (M2C_FIELD(body, s32 *, 0x470) & 0x80) {
        value = func_00350108();
    }

    M2C_FIELD(D_00697208, f32 *, 0x114) = value;
    vector = func_0047DACC((u128)0, 0.0f);
    M2C_FIELD(body, u128 *, 0x210) = vector;
    M2C_FIELD(body, u128 *, 0x230) = vector;
    M2C_FIELD(body, f32 *, 0x204) = zero;
    M2C_FIELD(body, f32 *, 0x200) = zero;
    M2C_FIELD(body, u128 *, 0x220) = vector;
    /* matching device: pass a zero vector through a general register. */
    u128 zeroBits = 0;
    __asm__("" : "+r"(zeroBits));
    height = func_0044C3A8((Vec)zeroBits);
    M2C_FIELD(body, f32 *, 0x24C) = height;
    M2C_FIELD(body, f32 *, 0x254) = height;
    M2C_FIELD(body, f32 *, 0x244) = zero;
    M2C_FIELD(body, f32 *, 0x240) = zero;
    M2C_FIELD(body, f32 *, 0x250) = height;
    if (func_00343800(body) == 0) {
        M2C_FIELD(body, f32 *, 0x240) = zero;
        M2C_FIELD(body, f32 *, 0x24C) = zero;
        M2C_FIELD(body, f32 *, 0x254) = zero;
        M2C_FIELD(body, f32 *, 0x250) = zero;
        /* matching device: leave the clear at +0x244 after the other stores. */
        __asm__ volatile("" ::: "memory");
        M2C_FIELD(body, f32 *, 0x244) = zero;
    }
}
