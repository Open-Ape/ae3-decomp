/* matching device: -Os -G0 -mvu0-use-vf1-vf31 enables VU registers. */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

/* matching device: bind the VU constant vector. */
register v4sf vz asm("vf0");

struct Obj;

/* The limit pair is float data; the vectors passed in registers are read as 128-bit integers, so the pair copy
   and those reads do not alias. */
struct Vec { f32 x, y, z, w; } __attribute__((aligned(16)));
struct Pair {
    Vec a;
    Vec b;
};

struct Owner {
    u8 pad0[0xA0];
    Pair limitA0;
    u8 padC0[0x80];
    Pair limit140;
};

struct Msg {
    Obj *self;
    u8 pad4[0xC];
    v4sf pos;
    v4sf vel;
    v4sf dir;
};

struct Obj {
    u8 pad00[0x60];
    v4sf pos;
    u8 pad70[0x20];
    v4sf vel;
    u8 padA0[0x50];
    Owner *owner;
    u8 padF4[4];
    u8 queue[0x24];
    f32 speed;
};

extern "C" {
void func_00239494(void *, u32, Msg);
s32 func_00238C80(v4sf *, u128, Pair *, u128, f32);
s32 func_00238D48(v4sf, Pair *);
void func_0020AF68(Obj *);

s32 func_004F6F28(Obj *self) {
    Msg m;
    v4sf out[1];
    Pair p;
    v4sf v, d, scaled;
    f32 inv;

    u128 point = (u128)self->pos;

    v = self->vel;
    d = __builtin_mips5900_vmul(15, v, v, v);
    scaled = __builtin_mips5900_vmulf(15, v, self->speed, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    m.pos = (v4sf)point;
    m.vel = scaled;
    m.self = self;
    m.dir = __builtin_mips5900_vmulf(15, v, inv, v);
    func_00239494(self->queue, 4, m);
    u128 pos = *(u128 *)&self->pos;
    u128 vel = *(u128 *)&self->vel;
    p = self->owner->limitA0;
    func_00238C80(out, pos, &p, vel, 1.0f);
    p = self->owner->limit140;
    func_00238D48(self->pos, &p);
    func_0020AF68(self);
    return 1;
}
}
