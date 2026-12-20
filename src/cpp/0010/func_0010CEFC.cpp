#include "common.h"

/* Inferred from the flag tests. The effect stores four optional references selected by two sets of flags. */
typedef int Quad __attribute__((vector_size(16)));
struct Name { Quad a, b; };
struct Handle { u8 bytes[4]; };
struct Effect {
    s32 active;
    u8 pad[4];
    s128 *points[4];
};
struct Owner {
    u8 pad[0x40];
    Name name;
    s128 points[4];
    u8 gap[0x30];
    union {
        Handle handle;
        u64 bits;
        struct { u32 value, flags; };
    };
};
extern "C" Effect *func_0016533C(Handle *);
extern "C" void *func_00165494(Handle *, const Name &, s128, s128, s128);

extern "C" void func_0010CEFC(Owner *self)
{
    Handle h;
    s128 *p0 = self->points;
    s128 *p1 = self->points + 1;
    Effect *old = func_0016533C(&self->handle);
    Name copy = self->name;
    s128 first;
    /* matching device: issue the first point load before the name stores. */
    asm("lq %0,%1" : "=r"(first) : "m"(*p0));
    /* matching device: delay the reset until the low half has been copied. */
    asm("" : "+r"(old) : "m"(copy.a));
    old->active = 0;
    func_00165494(&h, copy, first, self->points[2], *p1);
    self->handle = h;
    Effect *out = func_0016533C(&self->handle);
    if (self->bits & (0x11ULL << 33))
        out->points[1] = p1;
    if ((self->flags & 1) || (self->flags & 16))
        out->points[0] = p0;
    if (self->bits & (0x11ULL << 34))
        out->points[2] = self->points + 2;
    if (self->bits & (0x11ULL << 35))
        out->points[3] = self->points + 3;
}
