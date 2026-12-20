/* matching device: -Os -G0 -fno-schedule-insns --param max-pending-list-length=6 keeps the flag clears ahead of the state loads. */
#include "common.h"

/* Layouts inferred from the ID, paired state words and two position stores. */
struct State { s32 first, second; };
struct Owner {
    s32 pad, id;
    u8 pad8[0xA8];
    s128 position, previous;
};
struct Obj {
    void *vt;
    u8 pad[12];
    u128 v;
    s32 id, n;
    bool a, b, c;
    Owner *owner;
    State state;
    u8 pad38[4];
    u8 byte, b1, b2;
    u8 gap[0x70 - 0x3F];
    s16 a70, a72;
};

extern "C" {
extern u8 D_006B1F68[];
extern const u128 D_0070AB30;
extern const State D_0070AB40;

void func_00586C88(Obj *p, Owner *o, s128 pos, s32 flag)
{
    const State *pair = &D_0070AB40;
    s32 id = o->id;
    p->a = 0;
    p->v = D_0070AB30;
    s32 missing = -1;
    p->b = 0;
    p->c = 0;

    /* matching device: finish the byte clear before copying the state pair. */
    __asm__("" : "+r"(p) : "m"(p->b));
    s32 first = D_0070AB40.first;
    s32 second = pair->second;
    p->a72 = missing;
    o->previous = pos;
    p->id = id;
    p->vt = D_006B1F68;
    p->state.first = first;
    p->state.second = second;

    p->byte = flag;
    p->n = 0;
    p->owner = o;
    p->b1 = 0;
    p->b2 = 0;
    p->a70 = missing;
    o->position = pos;
}
}
