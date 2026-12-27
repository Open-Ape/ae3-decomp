#include "common.h"

/* Provisional field names follow the two quadword stores and the pair copy. */
typedef struct Pair { s32 a; s32 b; } Pair;
typedef struct Obj {
    void *vt;
    u8 pad4[0xC];
    u128 name;
    s32 target;
    s32 f24;
    u8 f28;
    u8 f29;
    u8 f2A;
    Pair range;
    u8 pad34[4];
    u8 f38;
    u8 f39;
    u8 f3A;
    u8 f3B;
    u8 pad3C[4];
    s32 f40;
    s32 f44;
    s32 f48;
    u8 pad4C[4];
    u128 f50;
    u128 f60;
    u128 f70;
    s32 f80;
    s32 f84;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    u8 pad98[8];
    s32 fA0;
    u8 padA4[0xC];
    u128 pos;
} Obj;

extern const u128 D_00711210;
extern const Pair D_00711220;
extern s32 PlayerHanging_vtable;

void PlayerHanging_construct(Obj *p, s32 target, u128 pos, s32 f38)
{
    p->pos = pos;
    p->name = D_00711210;
    p->target = target;
    p->f50 = 0;
    p->f60 = 0;
    p->f70 = 0;
    p->vt = &PlayerHanging_vtable;
    p->range = D_00711220;
    p->f38 = f38;
    p->f28 = 0;
    p->f29 = 0;
    p->f2A = 0;
    p->f39 = 0;
    p->f3A = 0;
    p->f3B = 0;
    p->f40 = 0;
    p->f44 = 0;
    p->f48 = 0;
    p->f80 = 0;
    p->f84 = 0;
    p->f88 = 0;
    p->f8C = 0;
    p->f90 = 0;
    p->f94 = 0;
    p->fA0 = 0;
    p->f24 = 0;
}
