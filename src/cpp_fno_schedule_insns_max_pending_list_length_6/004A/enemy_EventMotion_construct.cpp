/* matching device: -Os -G0 -fno-schedule-insns --param max-pending-list-length=6 preserves instruction ordering and register allocation. */
#include "common.h"

extern "C" char enemy_EventMotion_vtable[];
extern "C" char enemy_EventMotionSignals_vtable[];
extern "C" char enemy_EventMotion_ActionTracer_vtable[];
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

/* Builds the event motion controller, connects its puppet listener and initializes the shared action tracer on first
 * use. */
extern "C" void enemy_EventMotion_construct(Obj *p, Owner *o)
{
    p->f2C = 0;
    o->inner->link = &p->linkVt;
    p->owner = o;
    p->owner2 = o;
    p->self = p;
    p->vt = enemy_EventMotion_vtable;
    p->linkVt = enemy_EventMotionSignals_vtable;
    if (!D_0072CB20) {
        D_0072CB50 = enemy_EventMotion_ActionTracer_vtable;
        D_0072CB20 = 1;
    }
}
