#include "common.h"
#include "m2c_ee_packed.h"

extern f32 D_006302B8[];
s32 func_00450C98(u8 *);
s32 func_00451C14(void *);
void func_0026AF28(s32, s128);
void func_0026AF54(s32, f32);

/* matching device: -fno-optimize-sibling-calls preserves the shared epilogue. */
void func_00451324(u8 *self)
{
    f32 *p = D_006302B8;
    f32 *channel = p + *(s32 *)(self + 0x34);
    *channel -= 0.01f;
    if (*channel < 0.0f)
        *channel = 0.0f;
    if (func_00450C98(self)) {
        /* matching device: pack the four float words with ppacw. */
        s128 rgba = m2c_ee_vec4_bits(p[0], p[1], p[2], p[3]);
        s32 obj = func_00451C14(self);
        func_0026AF28(obj, rgba);
        func_0026AF54(func_00451C14(self), p[4]);
    }
}
