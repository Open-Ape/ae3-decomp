#include "common.h"

struct Sub { u8 pad[0x10]; };
struct Obj {
    u8 pad[0xA0];
    Sub subA0;
    Sub subB0;
};
struct S_4B3CD8 {
    s32 unk0;
    Obj *unk4;
};

extern "C" u8 func_0019E3AC(void *arg0, void *arg1); /* retyped u8 (build/famZ3/src/m2c/0019/func_0019E3AC.c) */

extern "C" u8 func_004B3CD8(S_4B3CD8 *self)
{
    Obj *obj = self->unk4;
    Sub *a = &obj->subA0;
    return func_0019E3AC(&obj->subB0, a);

}
