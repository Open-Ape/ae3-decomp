/* matching device: -fno-schedule-insns keeps the initial state loads together. */
#include "common.h"

typedef struct { s32 first, second; } State;
/* The owner field at offset 4 is copied to the new object at 0x20. */
typedef struct { s32 pad, id; } Owner;
typedef struct {
    void *vt;
    u8 pad4[0xC];
    u128 v10;
    s32 ownerId, f24;
    _Bool b28, b29, b2A;
    Owner *owner;
    State state;
    u8 pad38[0x18];
    s16 h50, h52;
    s32 f54;
    u8 pad58[0x10];
    s32 f68;
} Obj;
extern const u128 D_0070C3A0;
extern const State D_0070C3B0;
extern u8 D_006B2548[];

void func_00590344(Obj *p, Owner *o)
{
    p->owner = o;

    /* matching device: keep the state address, first word and sentinel in separate temporaries. */
    register const State *pair asm("t5") = &D_0070C3B0;
    p->v10 = D_0070C3A0;
    register s32 first asm("t3") = D_0070C3B0.first;
    register s32 missing asm("t4") = -1;
    s32 id = o->id;
    /* matching device: finish the vector copy before using the ID. */
    __asm__("" : "+r"(id) : "m"(p->v10));
    s32 second = pair->second;
    void *table = D_006B2548;
    /* matching device: schedule the vtable write behind the owner ID. */
    __asm__("" : "+r"(table) : "r"(id));
    p->ownerId = id;
    p->vt = table;
    p->state.first = first;
    p->state.second = second;
    p->h52 = missing;

    /* matching device: finish the sentinel write before the group of clears. */
    __asm__ volatile("" ::: "memory");
    p->f68 = 0;
    p->f24 = 0;
    p->b28 = 0;
    p->b29 = 0;
    p->b2A = 0;
    p->h50 = missing;
    p->f54 = 0;
}
