#include "game/entity/BarrelEntity.h"

typedef int Words __attribute__((vector_size(16)));
/* matching device: -mvu0-use-vf1-vf31 enables the VU vector operations. */
typedef float Vec __attribute__((vector_size(16)));

struct Name { s128 lo, hi; };

struct Item { u32 data; };

/* matching device: a hit that is filled in with integer fields; vector fields change the order of the stores. */
struct HitWords {
    s128 direction, position;
    f32 power;
    s128 kind;
    s64 serial;
};

extern "C" {
s32 func_00208CE8(void *, const Hit *);
s32 func_002460BC(void);
void func_002464B0(void *, s32, f32, f32);
void func_00373C18(Item *, Entity *, s32, const Hit *, f32);
void func_00373D30(Item *);
f32 Timer_get(f32 *);
void func_0037A7D0(Name *);
s32 func_0037A8AC(Entity *);
f32 func_004748AC(Vec, Vec);
extern s64 D_006A2F28;
extern s128 D_00715CF0;
extern const Name D_00715D00;
}

/* matching device: pack the low words of two lanes. */
static inline Words Pair(f32 y, f32 x)
{
    Words pair;
    __asm__("ppacw %0,%1,%2" : "=r"(pair) : "r"(y), "r"(x));
    return pair;
}

extern "C" s32 BarrelEntity_onHit(BarrelEntity *self, Entity *actor, s32 shape, const Hit *hit)
{
    if (Timer_get(&self->hitTime) > 0.1f) {
        if (func_0037A8AC(actor)) {
            Vec d = __builtin_mips5900_vsub(15, actor->position, self->position, actor->position);
            if (__builtin_sqrtf(func_004748AC(d, d)) < 80.0f) {
                s64 serial = D_006A2F28++;
                Words xy = Pair(100.0f, 0.0f);
                Words zw = Pair(0.0f, 0.0f);
                HitWords back;
                /* matching device: keep the serial live until the final store through msg. */
                HitWords *msg = &back;
                back.position = 0;
                back.direction = (s128)__builtin_mips5900_ppacw(zw, xy);
                back.power = 10.0f;
                back.kind = D_00715CF0;
                msg->serial = serial;
                actor->onHit(self, 0, (const Hit *)msg);
            }
        }
        self->hitTime = 0.0f;
        self->broken = true;
        func_002464B0(&self->shake, func_002460BC(), 1.0f, 1.0f);
        Name name = D_00715D00;
        func_0037A7D0(&name);
        Item *old = (Item *)self->damage;
        if (old) {
            func_00373D30(old);
            ::operator delete(old);
            self->damage = 0;
        }
        func_00208CE8(self->reactions, hit);
        f32 power = hit->power;
        Item *item = (Item *)::operator new(sizeof(Item));
        func_00373C18(item, actor, shape, hit, power);
        self->damage = item;
        return 1;
    }
    return 0;
}
