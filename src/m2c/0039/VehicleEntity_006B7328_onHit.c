#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

typedef struct { s128 part[2]; } Name;
void *func_00165518(void *, s128 *, s128, s128);
void func_0028FA34(s32, s32, f32, f32);
void Octaword_fromText(Name *, void *);
s32 func_00362178(Name *);
s32 func_0039CD40(void *, s32);
s32 func_003A5C60(void *, s32, s32, void *);
f32 func_003A5D04(void *);
void func_003A61BC(void *, s32, f32, f32);
extern Name D_0071F170;
extern char D_0071F190[], D_0071F1A0[];

s32 VehicleEntity_006B7328_onHit(void *self, s32 arg1, s32 arg2, void *event) {
    Name name;
    s128 result;
    s32 ok = func_003A5C60(self, arg1, arg2, event);
    if (ok) {
        if (M2C_FIELD(self, u8 *, 0x8D4) != 0) {
            f32 delta = -M2C_FIELD(event, f32 *, 0x20);
            f32 scale = func_003A5D04(self);
            f32 max = M2C_FIELD(self, f32 *, 0x64);
            f32 value = M2C_FIELD(self, f32 *, 0x60) + delta * scale;
            M2C_FIELD(self, f32 *, 0x60) = value;
            if (max < value) {
                M2C_FIELD(self, f32 *, 0x60) = max;
                /* matching device: keep the conditional store separate from the initial update. */
                __asm__ volatile("" ::: "memory");
            }
            func_003A61BC(self + 0x754, 2, 0.4f, 1.0f);
            name = D_0071F170;
            func_0028FA34(0, (s32)&name, 1.0f, 1.0f);
            /* matching device: finish using the copied name before reusing its storage. */
            __asm__ volatile("" ::: "memory");
            Octaword_fromText(&name, D_0071F190);
            func_00362178(&name);
            Octaword_fromText(&name, D_0071F1A0);
            s128 point = M2C_FIELD(event, s128 *, 0x10);
            /* matching device: hold the bits of 2.0f in t7 for both pairs. */
            register s32 two asm("t7") = 0x40000000;
            /* matching device: pack the two low lanes before setting up the high pair. */
            s128 low = m2c_ee_ppacw_bits(two, two);
            /* matching device: finish the lower pair before setting up the output pointer. */
            __asm__ volatile("" ::: "memory");
            /* matching device: keep a separate zero lane in t6. */
            register s32 zero asm("t6") = 0;
            /* matching device: build the upper lanes directly in the fourth argument. */
            register s128 high asm("a3");
            /* matching device: combine the zero lane with 2.0f before the final pack. */
            __asm__("ppacw %0,%1,%2" : "=r"(high) : "r"(zero), "r"(two));
            func_00165518(&result, name.part, point, m2c_ee_ppacw_bits(high, low));
            if ((u32)(M2C_FIELD(self, s32 *, 0x968) - 5) >= 6U) {
                func_0039CD40(self, 12);
            }
        } else {
            return 2;
        }
    }
    return ok != 0;
}
