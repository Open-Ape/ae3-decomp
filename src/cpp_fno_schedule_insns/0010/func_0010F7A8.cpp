#include "common.h"

struct T { u8 pad[0xFC]; s32 fFC; };
struct E { f32 f100; s32 f104; };
struct S { u8 pad[0x1C]; T *f1C; u8 pad20[0xE0]; E e[1]; };
extern "C" f32 func_0023CAE8(s32, s32);

extern "C" f32 func_0010F7A8(S *p, s32 i, f32 t)
{
    f32 v = func_0023CAE8(p->f1C->fFC, i);
    /* matching device: use min.s in place and disable pre-allocation scheduling for the store. */
    asm("min.s %0,%0,%1" : "+f"(v) : "f"(t));
    p->e[i].f100 = v;

    return v;
}
