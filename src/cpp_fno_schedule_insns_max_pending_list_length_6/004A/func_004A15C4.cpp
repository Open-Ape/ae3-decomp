/* matching device: -Os -G0 -fno-schedule-insns --param max-pending-list-length=6 preserves instruction ordering and register allocation. */
#include "common.h"

extern "C" char D_006A6BF0[];
extern "C" char D_006A6A58[];
extern "C" char D_006A6BD8[];
extern "C" signed char D_0072CB20;
extern "C" void *D_0072CB50;

struct Inner {
    u8 pad[0x10];
    void *link;
};

struct Owner {
    u8 pad[0x14];
    Inner *inner;
};

struct Obj {
    void *vt;
    Owner *owner;
    void *linkVt;
    Obj *self;
    Owner *owner2;
    u8 pad14[0x18];
    s32 f2C;
};

extern "C" void func_004A15C4(Obj *p, Owner *o)
{
    p->f2C = 0;
    o->inner->link = &p->linkVt;
    p->owner = o;
    p->owner2 = o;
    p->self = p;
    p->vt = D_006A6BF0;
    p->linkVt = D_006A6A58;
    if (!D_0072CB20) {
        D_0072CB50 = D_006A6BD8;
        D_0072CB20 = 1;
    }
}
