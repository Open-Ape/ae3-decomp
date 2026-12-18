#include "common.h"
#include "m2c_ee_packed.h"

s32 func_00255434(void *);
s32 func_00323F70(void *);
void func_00324114(void *, int);
s32 func_00326194(void *, s32, s32, f32);
void func_0034683C(void *);
s32 func_00581FEC(void *);
extern void *D_00649674;

/* Offsets inferred from the body at +0x20 and the vector copied from +0x40. */
/* matching device: -fno-optimize-sibling-calls keeps the final call before the epilogue. */
s32 func_00581D6C(u8 *p)
{
    s32 ok = 1;
    u8 *body = *(u8 **)(p + 0x20);
    /* matching device: pack the four scalar lanes with ppacw. */
    *(s128 *)(body + 0xD0) = m2c_ee_vec4_bits(0.0f, 7.5f, 0.0f, 0.0f);
    if (func_00323F70(*(void **)(body + 4)))
        ok = func_00581FEC(p);

    if (ok && func_00255434(D_00649674)) {
        void *object = *(void **)(body + 4);
        *(_Bool *)(p + 0x70) = 0;
        func_00324114(object, 1);
        s32 value = *(s32 *)(p + 0x38);
        /* matching device: keep the first body store before the next call setup. */
        while (0) {}
        *(s32 *)(body + 0x414) = 4;
        *(s32 *)(body + 0x418) = value;
        func_0034683C(body);

        s128 vec = *(s128 *)(p + 0x40);
        s32 mode = *(s32 *)(p + 0x38);
        void *current = *(void **)(p + 0x20);

        *(s128 *)(body + 0x760) = vec;
        return func_00326194(current, mode, 0, 0.0f);
    }
    return 0;
}
