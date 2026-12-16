#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4i(s32 x, s32 y, s32 z, s32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    v4si result;
    /* matching device: separate the zero pair and the packed default value. */
    __asm__("ppacw %0,%1,%2" : "=&r"(result) : "r"(zw), "r"(xy));
    return (u128)result;
}

struct O_004D2F28 {
    u8 pad[0x74];
    u8 *arr;
};

struct V_004D2F28 { u128 q; };

extern "C" V_004D2F28 func_004D2F28(O_004D2F28 *o, u32 i)
{
    V_004D2F28 r;
    /* matching device: keep the default vector separate from the result. */
    register u128 zero asm("t5") = MakeVec4i(0, 0, 0, 0);
    __asm__("" : "+r"(zero));
    r.q = zero;
    if (i < 64) {
        u8 *e = o->arr + i * 0x180;
        if (*(u8 *)(e + 0x20) != 0) {
            r = *(V_004D2F28 *)(e + 0xA0);
        }
    }
    return r;
}
