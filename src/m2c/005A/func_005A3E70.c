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
    f32 speed;
    s32 f38;
    s32 f3C;
    s32 f40;
    s32 f44;
    Sub sub;
} Obj;

extern const u128 D_0070FC60;
extern const Pair D_0070FC70;
extern s32 D_006B3428;
extern s32 D_006B3448;
void func_0032143C(void *, s32);

void func_005A3E70(Obj *p, s32 target, f32 speed)
{
    p->target = target;
    p->color = D_0070FC60;
    p->range = D_0070FC70;
    p->vt = &D_006B3428;
    p->speed = speed;
    p->f24 = 0;
    p->f28 = 0;
    p->f29 = 0;
    p->f2A = 0;
    p->f38 = 0;
    p->f3C = 0;
    p->f40 = 0;
    p->f44 = 0;
    func_0032143C(&p->sub, 300);
    p->sub.owner = p;
    p->sub.vt = &D_006B3448;
}
