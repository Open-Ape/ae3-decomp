#include "common.h"
#include "m2c_macros.h"

/* The two name arguments each use a pair of quadwords on the stack. */
typedef struct { s128 a, b; } Name;
typedef struct { u32 mt[624]; s32 mti; } MTState;

void func_002767F4(void *);
s32 func_00276B68(void *, Name *, s32, s32, f32);
void func_00277118(void *, u32, f32);
f32 func_002773D4(void *, s32, s32);
s64 func_0036F444(MTState *);
extern f32 D_00635488;
extern MTState D_00698E48;
extern Name D_006FBF00, D_006FBF20;

s32 func_002CCF04(void *self)
{
    Name name;
    if (M2C_FIELD(self, f32 *, 0x2B4) == 0.0f) {
        if (M2C_FIELD(self, s32 *, 0x2A8) > 0) {
            void *obj = M2C_FIELD(self, void **, 0x298);
            Name *copy = &name;
            *copy = D_006FBF00;
            if (func_00276B68(obj, &name, 0, 0, 0.0f))
                func_002767F4(obj);
            M2C_FIELD(self, f32 *, 0x2B8) = func_002773D4(obj, 0, 0);
            func_00277118(M2C_FIELD(self, void **, 0x298), 0, 2.0f);
            M2C_FIELD(self, f32 *, 0x2B8) *= 0.5f;
        } else {
            void *obj = M2C_FIELD(self, void **, 0x298);
            Name *copy = &name;
            *copy = D_006FBF20;
            if (func_00276B68(obj, &name, 0, 0, 0.0f))
                func_002767F4(obj);
            M2C_FIELD(self, f32 *, 0x2B8) = func_002773D4(obj, 0, 0);
        }

        f32 frame = D_00635488;
        /* matching device: finish the frame load before reloading the duration. */
        asm volatile("" ::: "memory");
        f32 duration = M2C_FIELD(self, f32 *, 0x2B8);
        /* matching device: issue the target load before preparing the flag in t7. */
        void *target;
        asm("lw %0,%1" : "=r"(target) : "m"(M2C_FIELD(self, void **, 0x298)));
        register s32 on asm("t7");
        asm volatile("li %0,1" : "=r"(on) : "r"(target));
        M2C_FIELD(target, u8 *, 0xF0) = on;
        M2C_FIELD(self, f32 *, 0x2B8) = duration - frame;
    }

    f32 elapsed = M2C_FIELD(self, f32 *, 0x2B4) + D_00635488;
    M2C_FIELD(self, f32 *, 0x2B4) = elapsed;
    if (M2C_FIELD(self, f32 *, 0x2B8) <= elapsed) {
        s32 count = M2C_FIELD(self, s32 *, 0x2A8) - 1;
        M2C_FIELD(self, s32 *, 0x2A8) = count;
        if (count < -1 && !(func_0036F444(&D_00698E48) & 0x100000)) {
            /* matching device: shift the low word of the signed 64-bit result directly. */
            u32 bits;
            asm("srl %0,%1,5" : "=r"(bits) : "r"(func_0036F444(&D_00698E48)));
            M2C_FIELD(self, s32 *, 0x2A8) = (bits & 3) + 1;
        }
        M2C_FIELD(self, f32 *, 0x2B4) = 0.0f;
        return 1;
    }
    return 0;
}
