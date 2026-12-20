#include "common.h"
#include "m2c_ee_packed.h"

/* The same width, height, spacing and origin fields are set in func_005BB918. */
struct DebugGrid {
    u8 pad[0x80];
    s32 width, height;
    f32 size;
    u8 pad8C[0x14];
    s128 pos;
};

extern "C" {
s32 func_0037A7AC();
f32 func_0044C3A8(s128);
f32 func_0044C3B8(s128);
s128 func_0044BD3C(f32, f32, f32, f32);
void func_0037966C(s128, s128, f32);

void func_005BBAFC(DebugGrid *grid)
{
    if (!func_0037A7AC())
        return;
    for (s32 row = 0; row < grid->height; ++row) {
        for (s32 col = 0; col < grid->width - 1; ++col) {
            /* matching device: hold the repeated color pair in t7 for the second pack. */
            register s128 pair asm("t7") = m2c_ee_ppacw_bits(1.0f, 0.0f);
            s128 color = m2c_ee_ppacw(pair, pair);
            s128 origin = grid->pos;
            /* matching device: extract the X component from the low word. */
            f32 base;
            __asm__("sll %0,%1,0" : "=r"(base) : "r"(origin));
            f32 x = base + grid->size * col;
            if ((u8)(row & 1))
                x -= grid->size * 0.5f;
            f32 z = func_0044C3B8(origin) + grid->size * row * 0.866025f;
            f32 y = func_0044C3A8(grid->pos);
            func_0037966C(func_0044BD3C(x, y, z, 1.0f), color, 5.0f);
        }
    }
}
}
