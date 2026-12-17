/* matching device: -Os -G0 -fno-optimize-sibling-calls retains the return after func_002CA28C. */
#include "common.h"
#include "m2c_macros.h"
#include "m2c_ee_packed.h"

void func_002CA28C(void *, s128, f32);
s32 func_0036F4AC(M2C_UNK *);
f32 func_0036F548(M2C_UNK *, f32, f32);
extern M2C_UNK D_00698E48;

void func_002C773C(void *self, s32 mask, f32 t)
{
    f32 y;
    f32 x;

    if (!(M2C_FIELD(self, s32 *, 0x280) & 0x40000000) && (func_0036F4AC(&D_00698E48) & mask)) {
        x = func_0036F548(&D_00698E48, -1.0f, 1.0f) * 20.0f;
        y = func_0036F548(&D_00698E48, 0.0f, 1.0f) * 50.0f + 20.0f;
        /* matching device: use EE ppacw to assemble the four float lanes in the argument register. */
        func_002CA28C(self,
                      m2c_ee_ppacw_bits(
                          m2c_ee_ppacw_bits(1.0f, func_0036F548(&D_00698E48, -1.0f, 1.0f) * 60.0f),
                          m2c_ee_ppacw_bits(y, x)),
                      t);
    }
}
