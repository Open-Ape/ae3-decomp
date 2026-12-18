/* matching device: folder enables the VU0 vector registers. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Lanes __attribute__((vector_size(16)));

static inline Lanes Pair(f32 x, f32 y)
{
    Lanes p;
    /* matching device: pack two scalar lanes without a stack conversion. */
    __asm__("ppacw %0,%1,%2" : "=r"(p) : "r"(y), "r"(x));
    return p;
}

static inline u128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    Lanes zw = Pair(z, w);
    Lanes xy = Pair(x, y);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

typedef void (*Fn)(void *, void *);
extern Fn D_006B32D0[];
typedef struct {
    void **owner;
    u8 active;
    u8 pad[11];
    Vec scale;
    void *objects[2];
} State;

void func_0033BCDC(State *self)
{
    if (self->owner[1]) {
        Fn *table = D_006B32D0;
        Fn **cb;
        void **p = self->objects;
        u32 i = 0;
        cb = &table;
        for (; i < 2; ++i) {
            void *obj = p[i];
            if (obj)
                (*cb)[0](cb, obj);
        }
        if (self->active) {
            Vec factor = (Vec)Pack(0.93f, 0.93f, 0.93f, 0.0f);
            self->scale = __builtin_mips5900_vmul(15, self->scale, factor, self->scale);
        }
        self->active = 0;
    }
}
