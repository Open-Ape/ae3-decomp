#include "common.h"

typedef long v2di __attribute__((mode(V2DI)));

/* low word of a quad as a float (the game's lane read) */
static inline f32 GetX(u128 v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

void *ValueInterfaceMap_get(void *, void *);
void Animator_setFirstTime(void *, f32);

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

/* Puts the animation of the model at once to the value anim_time, without waiting for the next update. */
void EntityModel_applyMotionTime(Inner **self)
{
    Inner *in = *self;
    void *target = in->def->target;
    if (target != 0) {
        Result *r = ValueInterfaceMap_get(in->table, D_00719FE8);
        register u128 q asm("$15") = r->q80; /* matching device: register pins */
        register f32 f asm("$15");
        __asm__("sll %0,%1,0" : "=r"(f) : "r"(q));
        Animator_setFirstTime(target, f);
    }
}

