#include "common.h"

/* Provisional field names follow the quadword, pair and float stores. */
typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Sub {
    void *vt;
    u8 pad4[8];
    void *owner;
} Sub;
typedef struct Obj {
    void *vt;
    u8 pad4[0xC];
    u128 color;
    s32 target;
    s32 f24;
    u8 f28;
    u8 f29;
    u8 f2A;
    Pair range;
    s32 f34;
    s32 f38;
    u8 f3C;
    s32 f40;
    s32 f44;
    s32 f48, f4C;
    Sub sub;
} Obj;

extern const u128 D_00710F00;
extern const Pair D_00710F10;
extern s32 D_006B3730;
extern s32 D_006B3750;
void func_0032143C(void *, s32);

void func_005AD260(Obj *p, s32 target)
{
    p->color = D_00710F00;
    p->target = target;
    p->vt = &D_006B3730;
    p->range = D_00710F10;
    p->f24 = 0;
    p->f28 = 0;
    p->f29 = 0;
    p->f2A = 0;
    p->f34 = 0;
    p->f38 = 0;
    p->f3C = 0;
    p->f44 = 0;
    p->f48 = 0;
    func_0032143C(&p->sub, 300);
    p->sub.owner = p;
    p->sub.vt = &D_006B3750;
}
