#include "common.h"
#include "m2c_macros.h"

typedef f32 (*Callback)(f32);
void func_0031F880(void *, void *, s128, Callback, f32);
f32 func_003317FC(f32);

/* matching device: clamp the initial time with the EE minimum instruction. */
static inline f32 minimum(f32 a, f32 b)
{
    f32 result;
    asm("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* func_0031F880 receives the packed vector, callback and time from the caller. */
void func_0031F994(u8 *self, s128 v, Callback cb, f32 time)
{
    func_0031F880(self, self + 0x430, v, cb, time);
    f32 zero = 0.0f;
    M2C_FIELD(self, f32 *, 0x498) = zero;
    f32 limit = minimum(zero, 1.0f);
    M2C_FIELD(self, f32 *, 0x4A8) = M2C_FIELD(self, f32 *, 0x4A4);
    M2C_FIELD(self, f32 *, 0x4C0) = M2C_FIELD(self, f32 *, 0x4BC);
    M2C_FIELD(self, f32 *, 0x4C4) = 4.5f;
    M2C_FIELD(self, f32 *, 0x49C) = 1.0f;
    M2C_FIELD(self, f32 *, 0x4B4) = 1.0f;
    M2C_FIELD(self, f32 *, 0x498) = limit;
    M2C_FIELD(self, f32 *, 0x4B0) = limit;
    M2C_FIELD(self, f32 *, 0x4AC) = 0.0f;
    M2C_FIELD(self, Callback *, 0x4A0) = func_003317FC;
    M2C_FIELD(self, Callback *, 0x4B8) = func_003317FC;
}
