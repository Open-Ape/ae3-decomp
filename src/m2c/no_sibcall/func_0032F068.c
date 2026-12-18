#include "common.h"

/* matching device: keep the final call and epilogue with -fno-optimize-sibling-calls. */

typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

s32 func_003563C8(void *, s128, f32, f32);
s32 func_003564C4(void *, s128, f32);
s32 func_003565B0(void *, s128, f32);

void func_0032F068(u8 *self)
{
    u8 *target = self + 0x60;
    if (!(*(u8 **)(self + 0x58))[0x46]) {
        *(s32 *)(self + 0x354) = 1;
    } else {
        func_003563C8(target, *(s128 *)(self + 0x390), 0.8f, 0.5f);
        func_003564C4(target, *(s128 *)(self + 0x390), 10.0f);
        u8 *obj = *(u8 **)(*(u8 **)(self + 0x58) + 4);
        s128 pos = *(s128 *)(obj + 0x20);
        s32 y = *(s32 *)(obj + 0x5C);
        /* matching device: insert the scalar as the second packed lane. */
        v4si lo;
        __asm__("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(pos));
        v2di hi = __builtin_mips5900_pcpyud((v2di)pos, (v2di)pos);
        s128 adjusted = (s128)__builtin_mips5900_pcpyld(hi, (v2di)(s128)lo);
        func_003565B0(target, adjusted, 40.0f);
    }
}
