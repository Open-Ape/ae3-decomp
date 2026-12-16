#include "common.h"

s32 func_0023C168(s32 a, s32 b);
typedef struct {
    u8 b[64];
} Elem276;

s32 func_0023CE90(s32 a);
s128 *func_00275FF8(void *a);
void func_00441F40(s128 *m);
typedef float v4sf __attribute__((vector_size(16)));
v4sf *func_00441F70(s128 *m, s128 *a, Elem276 *b);

s128 *func_0027641C(s128 *arg0, void *arg1, s32 arg2)
{
    s32 idx;
    Elem276 *e;
    s128 *m;

    idx = func_0023C168(*((s32 *)(((s8 *)(*((void **)(((s8 *)arg1) + 0x1C)))) + 0xFC)), arg2);
    e = (Elem276 *)func_0023CE90(*((s32 *)(((s8 *)(*((void **)(((s8 *)arg1) + 0x1C)))) + 0xFC)));
    m = func_00275FF8(arg1);
    e = &e[idx];
    /* matching device: preserve the neighboring load and store order. */
    __asm__("" : "+r"(e));
    func_00441F40(arg0);
    func_00441F70(arg0, m, e);
    return arg0;
}
