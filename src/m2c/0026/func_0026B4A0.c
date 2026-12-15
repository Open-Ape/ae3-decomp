#include "common.h"

typedef struct {
    u8 pad0[0xC4];
    s32 count;
} Sub_0026B4A0;
typedef struct {
    u8 pad0[0xFC];
    Sub_0026B4A0 *sub;
} Obj_0026B4A0;

extern s32 func_0023C180(Sub_0026B4A0 *, s32);
extern s32 func_0023EA34(Sub_0026B4A0 *, s32);

s32 func_0026B4A0(Obj_0026B4A0 *o)
{
    s32 n = 0;
    s32 i;
    s32 c = o->sub->count;
    for (i = 0; i < c; i++) {
        if (func_0023EA34(o->sub, func_0023C180(o->sub, i))) {
            n++;
        }
    }
    return n;
}
