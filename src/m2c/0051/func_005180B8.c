#include "common.h"

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    u8 *src;
} Obj;

typedef struct {
    u8 pad0[0xCC];
    u8 flags[0x23A];
} Dst;

void func_0026FB24(Dst *, s32);

void func_005180B8(Obj *p, Dst *d)
{
    s32 i;

    func_0026FB24(d, p->f18);
    for (i = 0; i < 0x23A; i++) {
        if (p->src[i]) {
            d->flags[i] = 1;
        } else {
            d->flags[i] = 0;
        }
    }
}
