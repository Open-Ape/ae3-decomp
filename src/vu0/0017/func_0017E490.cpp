#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

struct Body_0017E490 {
    u8 pad[0x40];
    v4sf pos;
    v4sf vel;
};

struct Obj_0017E490 {
    u8 pad0[4];
    Body_0017E490 *body;
    u8 pad8[0x38 - 8];
    f32 dist;
    f32 maxDist;
    u8 pad40[4];
    f32 speed;
    u8 pad48[0x6A - 0x48];
    bool stopped;
    bool reverse;
};

extern "C" f32 D_00635488;
extern "C" void func_00276234(Body_0017E490 *, v4sf *) throw();

extern "C" s32 func_0017E490(Obj_0017E490 *self)
{
    if (self->stopped)
        return 0;
    f32 speed = self->speed;
    if (speed == 0.0f)
        return 0;
    Body_0017E490 *b = self->body;
    if (b == 0)
        return 0;
    v4sf dir;
    if (self->reverse) {
        dir = __builtin_mips5900_vsub(15, vz, vz, dir);
        dir = __builtin_mips5900_vsub(15, dir, b->vel, dir);
    } else {
        dir = b->vel;
    }
    f32 d = self->dist - speed * D_00635488;
    self->dist = d;
    if (d < 0.0f)
        self->dist = 0.0f;
    if (self->dist > self->maxDist)
        self->dist = self->maxDist;
    v4sf v = __builtin_mips5900_vmulf(15, dir, self->dist, v);
    v = __builtin_mips5900_vmulf(15, v, D_00635488, v);
    v4sf pos = __builtin_mips5900_vadd(15, b->pos, v, pos);
    func_00276234(b, &pos);
    return 0;
}
