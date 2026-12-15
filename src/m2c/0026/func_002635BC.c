#include "common.h"

typedef struct {
    s32 w[12];
} Elem263;

typedef struct {
    u8 pad[0x5C];
    Elem263 *start;
    Elem263 *finish;
} Obj263;

void func_0025FF10(Elem263 *a, Elem263 *b, f32 t, s32 c);

void func_002635BC(Obj263 *self, Elem263 *src, f32 t)
{
    u32 i = 0;

    goto test;
body:
    {
        u32 off = i * 0x30;
        func_0025FF10((Elem263 *)((u8 *)self->start + off), (Elem263 *)((u8 *)src + off), t, 0);
        i++;
    }
test:
    if (i < (u32)(self->finish - self->start))
        goto body;
}
