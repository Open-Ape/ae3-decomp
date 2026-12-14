#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* low word of a quad as a float (the game's lane read) */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void *func_0037B2D4(void *, void *);
void func_0023C898(void *, f32);

extern u8 D_00719FE8[];

typedef struct {
    u8 pad[0x80];
    u128 q80;
} Result;

typedef struct {
    u8 pad[0xFC];
    void *target;
} Def;

typedef struct {
    Def *def;
    u8 pad[0x1A4];
    u8 table[1];
} Inner;

void func_0037F268(Inner **self)
{
    Inner *in = *self;
    void *target = in->def->target;
    if (target != 0) {
        Result *r = func_0037B2D4(in->table, D_00719FE8);
        register u128 q asm("$15") = r->q80; /* matching device: register pins */
        register f32 f asm("$15");
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(q));
        func_0023C898(target, f);
    }
}

