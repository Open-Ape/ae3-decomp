#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 type;
} E_0024F134;

typedef struct {
    u8 pad0[0xC];
    s32 stride;
    u8 pad10[0x1C];
    u8 *base;
    u8 pad30[0x4];
    E_0024F134 *entries;
} S_0024F134;

s32 func_0024EFCC(u8 *, s32);

u8 *func_0024F134(S_0024F134 *p, s32 arg1)
{
    s32 i = func_0024EFCC(p, arg1);
    u8 *r;

    if (i >= 0) {
        if (p->entries[i].type == 3) {
            r = p->base + p->stride * i;
        } else {
            r = 0;
        }
    } else {
        r = 0;
    }
    return r;
}
