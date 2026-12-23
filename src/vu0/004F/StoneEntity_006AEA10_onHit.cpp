#include "game/entity/StoneEntity_006AEA10.h"

/* matching device: -mvu0-use-vf1-vf31 enables vector operations and vf0 supplies the constant vector. */
typedef float V __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
register V unit asm("vf0");

static inline V negate(V v)
{
    V zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* matching device: pack the scalar lanes before combining the two halves. */
static inline Words pair(f32 high, f32 low)
{
    Words result;
    asm("ppacw %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy = pair(y, x);
    Words zw = pair(w, z);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* Byte-string pair as in func_004F8C60: a u128 pair would conflict with the position load. */
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Event {
    Entity *owner;
    s128 position, velocity, direction;
};

extern "C" {
void func_00239494(void *, u32, Event);
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
void func_004F8C60(StoneEntity_006AEA10 *, V);

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
s32 StoneEntity_006AEA10_onHit(StoneEntity_006AEA10 *self, Entity *, s32, const Hit *hit)
{
    Event event;
    event.owner = self;
    event.position = (s128 &)self->location;
    event.velocity = (s128 &)self->velocity;
    event.direction = (s128 &)self->direction;
    func_00239494(&self->link, 4, event);

    Handle out;
    Pair effect = (const Pair &)self->params->struckEffect;
    func_00238C80(&out, (s128 &)self->location, &effect, vector(0.0f, 1.0f, 0.0f, 0.0f), 1.0f);
    func_004F8C60(self, negate(hit->direction));
    return 1;
}
}
