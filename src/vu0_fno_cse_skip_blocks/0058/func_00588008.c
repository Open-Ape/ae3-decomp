/* matching device: -fno-cse-skip-blocks keeps the packed constants in their original registers. */
#include "common.h"
#include "m2c_macros.h"

void *func_0031AF8C(void *, void *, s32, f32);
s32 func_00343800(void *);
s32 func_00343FB8(void *);
void *func_00344DA0(void *);
s32 func_00344E14(u8 *);
void func_003451C0(void *, f32);
s32 func_00350FA8(s32, s32);
s32 func_00351218(void *);
typedef float v4sf __attribute__((vector_size(16)));
v4sf func_00359DE4(void);
s32 func_005881B4(void *, u8);
s32 func_005884B4(void *, s32, s32);
extern const s32 D_0070AD08[2];
extern M2C_UNK D_0070AD10;

/* matching device: pack the low lanes without converting to 128-bit arithmetic. */
#define EE_ppacw(a, b) ({ s128 packed; __asm__ volatile("ppacw %0,%1,%2" : "=r"(packed) : "r"(a), "r"(b)); packed; })

s32 func_00588008(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 timer;
    s32 next;
    s32 result;
    void *actor;

    actor = M2C_FIELD(arg0, void **, 0x20);
    func_003451C0(actor, 3.1415923f);
    v4sf direction = func_00359DE4();
    /* matching device: keep the half constant in t7 and the first pair in t5. */
    register s32 half asm("t7") = 0x3F000000;
    register s128 xy asm("t5");
    /* matching device: pack both words before reusing t7 for zero. */
    __asm__ volatile("ppacw %0,%1,%2" : "=r"(xy) : "r"(half), "r"(0x3E4CCCCD));

    s128 zw = EE_ppacw(0, 0x3E4CCCCD);
    s128 scale = EE_ppacw(zw, xy);
    timer = M2C_FIELD(arg0, s32 *, 0x3C);
    /* matching device: read the timer before storing the scaled vector. */
    __asm__ volatile("" ::: "memory");
    M2C_FIELD(actor, s128 *, 0xD0) = (s128)__builtin_mips5900_vmul(15, direction, (v4sf)scale, direction);
    if (timer > 0) {
        next = timer - 1;
        M2C_FIELD(arg0, s32 *, 0x3C) = next;
        if (next == 0) {
            func_005884B4(arg0, 0, 1);
        }
    }
    if (M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x64) >= 6) {
        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (M2C_FIELD(arg0, s32 *, 0x38) + 1);
        func_005881B4(arg0, 0);
        func_005884B4(arg0, M2C_FIELD(arg0, s32 *, 0x38), 0);
    }
    if (func_00344E14(actor) &&
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), f32 *, 0x68) > 0.25f &&
        --M2C_FIELD(arg0, s32 *, 0x38) < 0) {
        func_00350FA8((s32)sp, (s32)&D_0070AD10);
        func_0031AF8C(func_00344DA0(actor), sp, 0, 1.0f);
        M2C_FIELD(arg0, s32 *, 0x30) = (s32) D_0070AD08[0];
        M2C_FIELD(arg0, s32 *, 0x34) = (s32) D_0070AD08[1];
        result = func_00351218(arg0);
    } else {
        result = 0;
        if (M2C_FIELD(arg0, u8 *, 0x40) != 0) {
            func_00343FB8(actor);
            if (func_00343800(actor) == 0) {
                M2C_FIELD(arg0, _Bool *, 0x40) = 0U;
            }
            /* matching device: restate the zero result after the calls to preserve their branch layout. */
            result = 0;
        }
    }
    return result;
}
