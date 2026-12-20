#include "common.h"

typedef int Vec __attribute__((vector_size(16)));

/* matching device: pack the scalar lane pairs with ppacw. */
static inline Vec pair(f32 top, f32 bottom)
{
    Vec result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(top), "r"(bottom));
    return result;
}

/* Offsets inferred from the two parameter copies and the effect calls. */
struct Pair { Vec a, b; };
struct Params {
    u8 pad[0xA0];
    Pair first;
    u8 gap[0xC0];
    Pair second;
};
struct Obj;
struct Event {
    Obj *owner;
    Vec position, first, second;
};
struct Obj {
    u8 pad[0x60];
    Vec position;
    u8 pad70[0x64];
    Params *p;
    u8 padD8[4];
    u8 event[0x24];
    u16 slot[2];
};

extern "C" {
void func_00239494(void *, u32, Event);
s32 func_00238C80(void *, Vec, Pair *, Vec, f32);
s32 func_00238D48(s128, const Pair *);
void func_0020AF68(Obj *);
s32 func_001651E4(void *);
void func_00165220(u16 *);

s32 func_004F8050(Obj *self)
{
    struct { u128 result; Pair params; } work;
    Event event;

    /* matching device: hold the high pair separately through the final pack. */
    register Vec high asm("s0") = pair(0.0f, 0.0f);
    Vec low = pair(1.0f, 0.0f);
    Vec dir = __builtin_mips5900_ppacw(high, low);
    work.params = self->p->first;
    func_00238C80(&work.result, self->position, &work.params, dir, 1.0f);
    work.params = self->p->second;
    func_00238D48((s128)self->position, &work.params);
    event.position = self->position;
    /* matching device: set the event owner before passing the type in a1. */
    register u32 type asm("a1");
    asm("sw %2,%0\n\tli %1,4" : "=m"(event.owner), "=r"(type) : "r"(self), "r"(event.position));
    /* matching device: order the owner and position before the direction copies. */
    asm("" : "+r"(dir) : "m"(event.position));
    event.first = dir;
    event.second = dir;
    func_00239494(self->event, type, event);
    func_0020AF68(self);
    if (func_001651E4(self->slot))
        func_00165220(self->slot);
    return 1;
}
}
