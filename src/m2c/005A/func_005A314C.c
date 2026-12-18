#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void func_002B1238(void *, f32);
void func_00344EA4(void *, f32);
s32 func_00351218(void *);
s32 **func_0052565C(s32);
extern s32 D_0070F6E0[2];
extern s32 D_0070F6E8[2];

static inline s32 FloatWord(f32 value)
{
    union { f32 f; s32 i; } bits;
    bits.f = value;
    return bits.i;
}

/* The counter and decay factor are inferred from the update at 0x50 and 0x58. */
s32 func_005A314C(void *self)
{
    f32 value;
    f32 initial;
    s32 remaining;
    s32 second;
    /* matching device: keep the first state word in t7 at the branch join. */
    register s32 first asm("t7");
    s32 result;
    u8 *actor;

    initial = M2C_FIELD(M2C_FIELD(self, void **, 0x2C), f32 *, 0x38);
    actor = M2C_FIELD(self, u8 **, 0x20);
    func_002B1238(func_0052565C(0), initial);
    value = M2C_FIELD(self, f32 *, 0x58);
    remaining = M2C_FIELD(self, s32 *, 0x50) - 1;
    M2C_FIELD(self, s32 *, 0x50) = remaining;
    result = 0;
    M2C_FIELD(self, f32 *, 0x58) = value * 0.95f;
    /* matching device: retain the original float until the scale has been applied. */
    __asm__("" : "+f"(value));
    /* matching device: insert the offset in the Y lane of a cleared quadword. */
    s128 low = 0;
    __asm__("pextlw %0,%1,%2" : "=r"(low) : "r"(FloatWord(value + 6.0f)), "r"((s128)0));
    M2C_FIELD(actor, s128 *, 0xD0) = m2c_ee_pcpyld(m2c_ee_pcpyud(0, 0), low);

    if (remaining == 0) {
        M2C_FIELD(actor, s32 *, 0x48C) &= ~0x100;
        func_00344EA4(actor, 1.5f);
        M2C_FIELD(self, f32 *, 0x58) = 0.0f;
        M2C_FIELD(self, s32 *, 0xB8) = 5;
        const s32 *alternate = D_0070F6E8;
        /* matching device: preserve the default state address in t3 across the test. */
        register const s32 *usual asm("t3") = D_0070F6E0;
        if (M2C_FIELD(self, s32 *, 0xB4) == 11) {
            first = D_0070F6E8[0];
            second = alternate[1];
        } else {
            first = D_0070F6E0[0];
            second = usual[1];
        }
        M2C_FIELD(self, s32 *, 0x30) = first;
        M2C_FIELD(self, s32 *, 0x34) = second;
        result = func_00351218(self);
    }
    return result;
}
