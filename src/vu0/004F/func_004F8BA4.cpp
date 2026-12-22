#include "common.h"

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

/* Layout and field names inferred from the event copies and the sibling updates. */
struct Obj;
/* Byte-string pair as in func_004F8C60: a u128 pair would conflict with the position load. */
struct Pair { u8 a[16], b[16]; } __attribute__((aligned(16)));
struct Handle { u16 index, generation; };
struct Params {
    u8 pad00[0xA0];
    Pair effect;
};
struct Event {
    Obj *owner;
    s128 position, velocity, direction;
};
struct Obj {
    u8 pad00[0x60];
    s128 position;
    u8 pad70[0x10];
    s128 direction;
    u8 pad90[0x10];
    s128 velocity;
    u8 padB0[0x8C];
    Params *params;
    u8 pad140[4];
    u8 queue[8];
};

extern "C" {
void func_00239494(void *, u32, Event);
Handle *func_00238C80(Handle *, u128, Pair *, u128, f32);
void func_004F8C60(Obj *, V);

s32 func_004F8BA4(Obj *self, s32, s32, const V *normal)
{
    Event event;
    event.owner = self;
    event.position = self->position;
    event.velocity = self->velocity;
    event.direction = self->direction;
    func_00239494(self->queue, 4, event);

    Handle out;
    Pair effect = self->params->effect;
    func_00238C80(&out, self->position, &effect, vector(0.0f, 1.0f, 0.0f, 0.0f), 1.0f);
    func_004F8C60(self, negate(*normal));
    return 1;
}
}
