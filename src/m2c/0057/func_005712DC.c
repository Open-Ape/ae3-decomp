#include "common.h"

typedef struct Block { u128 q[5]; } Block;
typedef struct Other Other;
struct Other { s32 (**vt)(Other *); };
typedef struct Obj {
    u8 pad0[0x38];
    Other *other;
    u8 pad3C[4];
    _Bool busy;
    u8 pad41[3];
    s32 kind;
    u8 pad48[8];
    Block data;
} Obj;

s32 func_005712DC(Obj *p, s32 kind, Block *src)
{
    if (p->other) {
        s32 r = p->other->vt[2](p->other);
        if (r) {
            return r;
        }
    }
    p->kind = kind;
    p->data = *src;
    p->busy = 1;
    return 1;
}
