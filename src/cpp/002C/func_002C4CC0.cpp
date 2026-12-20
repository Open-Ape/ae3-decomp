#include "common.h"

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

static inline f32 lane(Words value)
{
    f32 x;
    /* matching device: read the low word of an EE vector. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(value));
    return x;
}

/* Partial layout inferred from the projection call and the linked flag update. */
struct Object {
    u8 pad[8];
    Object *next;
    s32 padC;
    u32 flags;
    u8 pad14[12];
    u128 position;
    void *model;
    s32 timer;
};
extern "C" {
extern void *D_0064943C;
extern s32 D_00649DC4;
Words func_002544B4(void *, u128);
void func_0038EBB8(void *, f32, f32);
void func_0038DBF8(void *, s32, f32);
void func_0038D9CC(void *, s32);
}

extern "C" void func_002C4CC0(Object *self)
{
    /* matching device: keep self live for the position load in the call delay slot. */
    asm("" : "+r"(self));
    Words v = func_002544B4(D_0064943C, self->position);
    f32 x = lane(v);
    f32 y = lane(__builtin_mips5900_prot3w(v));
    Words upper = (Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0);
    f32 z = lane(upper);
    f32 w = lane(__builtin_mips5900_prot3w(upper));
    s32 value = z >= w;
    u8 flip = value;
    if (flip) {
        x = -x;
        y = -y;
    }
    f32 margin = 32.0f / (D_00649DC4 * 0.5f);
    /* matching device: preserve min.s and max.s and add the negative lower offset. */
    x = (x <? 0.6875f) >? -0.6875f;
    y = (y <? (1.0f - margin)) >? (margin + -1.0f);
    func_0038EBB8(self->model, x * 0.5f, y * 0.5f);
    if (self->timer > 32)
        func_0038DBF8(self->model, 0, 1.0f);
    else
        func_0038DBF8(self->model, 0, self->timer * 0.03125f);
    func_0038D9CC(self->model, 8);
    if (--self->timer < 0) {
        self->flags |= 6;
        for (Object *p = self->next; p; p = p->next)
            p->flags |= 6;
    }
}
