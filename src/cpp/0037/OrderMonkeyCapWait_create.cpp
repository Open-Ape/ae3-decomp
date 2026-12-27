#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: use the architectural vf0 vector. */
register v4sf vz asm("vf0");

struct Name {
    u128 a, b;
};

/* Partial layouts inferred from the two vector stores, name copy and lookup. */
struct Info {
    u8 pad[0x3B8];
    s32 f3B8;
};

struct Obj {
    void *vtbl;
    u8 pad4[0xC];
    v4sf f10;
    v4sf f20;
    s32 f30;
    u8 pad34[0xC];
    s32 f40;
    u8 pad44[0xC];
    Name name;
    s32 f70;
    u8 pad74[0xC];
};

extern "C" {
extern char OrderMonkeyCapWait_vtable[];
Info *OrderMonkeyCapWait_findProfile(Obj *, Name *);
}

/* Makes the order that waits until a named monkey is caught; the number of the monkey is looked up at once. */
extern "C" Obj *OrderMonkeyCapWait_create(const Name &name)
{
    Obj *o = (Obj *)operator new(sizeof(Obj));
    o->vtbl = OrderMonkeyCapWait_vtable;
    o->f20 = vz;
    /* matching device: separate the first vector from the incoming name. */
    v4sf *__restrict first = &o->f10;
    *first = vz;
    o->f30 = 0;
    o->name = name;
    /* matching device: keep the word clear after both name loads. */
    __builtin_memset(&o->f40, 0, 4);
    o->f70 = OrderMonkeyCapWait_findProfile(o, &o->name)->f3B8;
    return o;
}
