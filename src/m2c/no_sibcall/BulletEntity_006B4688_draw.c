/* matching device: -fno-optimize-sibling-calls keeps the final call in the frame. */
#include "m2c_ee_packed.h"
#include "common.h"
#include "m2c_macros.h"

void func_00285EEC(s128, M2C_UNK, f32, f32);
void func_003794F8(s128, s128, f32);
void func_00379EF8(void *, s128, u8);
s32 isDebugDisplayOn(void);

/* matching device: allow scalar inputs to ppacw */
#define EE_ppacw(a, b) m2c_ee_ppacw_bits(a, b)
void BulletEntity_006B4688_draw(void *arg0) {
    s128 temp_s0;
    /* matching device: pin temp_s0_2 to its original register. */
    register s128 temp_s0_2 asm("s0");

    if (isDebugDisplayOn() != 0) {
        f32 one = 1.0f;
        temp_s0 = EE_ppacw(one, 0.0f);
        func_003794F8(M2C_FIELD(arg0, s128 *, 0x30), EE_ppacw(temp_s0, temp_s0), 30.0f);
        s128 pair = EE_ppacw(one, one);
        /* matching device: issue the pair pack before materializing the bits of 10.0f. */
        __asm__ volatile("" : : "r"(pair));
        s32 ten = 0x41200000;
        temp_s0_2 = EE_ppacw(temp_s0, pair);

        M2C_FIELD(arg0, s128 *, 0x380) = EE_ppacw(EE_ppacw(one, ten), EE_ppacw(ten, ten));
        func_00379EF8(arg0 + 0x360, temp_s0_2, 0);
    }
    func_00285EEC(M2C_FIELD(arg0, s128 *, 0x30), 0, 20.0f, 500.0f);
}
