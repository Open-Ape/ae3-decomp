#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

f32 func_00604C38(void *);

static inline s128 SetY(s128 v, f32 y)
{
    s128 hi = m2c_ee_pcpyud(v, v);
    s128 lo;
    /* matching device: replace Y while preserving X */
    __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(hi, lo);
}

void func_005FE948(void *self)
{
    void *obj = M2C_FIELD(self, void **, 0x14);
    s128 pos = M2C_FIELD(obj, s128 *, 0x660);
    f32 k = func_00604C38(self);
    f32 y = M2C_FIELD(self, f32 *, 0x40) + M2C_FIELD(obj, f32 *, 0x1C4) * k;
    M2C_FIELD(obj, s128 *, 0x660) = SetY(pos, y);
}
