#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

static inline f32 GetX(v4sf v)
{
    f32 f;
    /* matching device: extract the low word as a scalar float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

struct Matrix {
    s128 q[4];
};
/* The item of DebugPrimitive_Axes_constructInColor, which takes the value as an argument. */
struct Item {
    void *vtable;
    bool enabled, active, special;
    Matrix transform;
    u128 value;
    bool clear;
};
extern "C" u8 DebugPrimitive_Axes_vtable[];

/* Sets the transform and keeps the value that the item already holds. */
extern "C" void DebugPrimitive_Axes_construct(Item *self, const Matrix &m)
{
    self->transform.q[0] = m.q[0];
    self->transform.q[1] = m.q[1];
    self->transform.q[2] = m.q[2];
    self->transform.q[3] = m.q[3];
    self->enabled = true;
    self->active = true;
    self->vtable = DebugPrimitive_Axes_vtable;
    self->special = false;
    self->clear = true;
    u128 value = self->value;
    v2di high = __builtin_mips5900_pcpyud((v2di)value, (v2di)(u128)0);
    f32 w = GetX((v4sf)__builtin_mips5900_prot3w((v4si)high));
    /* The compiler drops this store after register allocation: the field already holds the value. */
    self->value = value;
    if (w != 1.0f) {
        /* matching device: reload the flag in the conditional block. */
        int one;
        asm("li %0,1" : "=r"(one));
        *(u8 *)&self->special = one;
    }
}
