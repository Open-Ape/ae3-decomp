/* matching device: -Os -G0 -mvu0-use-vf1-vf31 enables VU registers. */
#include "game/entity/MissileEntity.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: bind the VU constant vector. */
register v4sf vz asm("vf0");

/* The limit pair is float data; the vectors passed in registers are read as 128-bit integers, so the pair copy
   and those reads do not alias. */
struct Vec { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Pair {
    Vec a;
    Vec b;
};

struct Msg {
    Entity *self;
    u8 pad4[0xC];
    v4sf pos;
    v4sf vel;
    v4sf dir;
};

extern "C" {
void func_00239494(void *, u32, Msg);
s32 func_00238C80(v4sf *, u128, Pair *, u128, f32);
s32 func_00238D48(v4sf, Pair *);
void Entity_kill(Entity *);

s32 MissileEntity_onHit(MissileEntity *self) {
    Msg m;
    v4sf out[1];
    Pair p;
    v4sf v, d, scaled;
    f32 inv;

    u128 point = (u128)self->location;

    v = self->direction;
    d = __builtin_mips5900_vmul(15, v, v, v);
    scaled = __builtin_mips5900_vmulf(15, v, self->speed, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    m.pos = (v4sf)point;
    m.vel = scaled;
    m.self = self;
    m.dir = __builtin_mips5900_vmulf(15, v, inv, v);
    func_00239494(&self->link, 4, m);
    u128 pos = *(u128 *)&self->location;
    u128 vel = *(u128 *)&self->direction;
    p = (const Pair &)self->params->endEffect;
    func_00238C80(out, pos, &p, vel, 1.0f);
    p = (const Pair &)self->params->endSound;
    func_00238D48(self->location, &p);
    Entity_kill(self);
    return 1;
}
}
