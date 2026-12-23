#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* The by-value block contains five vectors, starting at 0x160. */
struct Params { s128 vectors[5]; };
struct boss_Laser_006A48B8 {
    u8 pad[0x58];
    s32 state;
    u8 gap[0xA4];
    s128 dir, scale;
    f32 rate;
    u8 gap124[12];
    s128 start, end;
    f32 size, depth;
    u8 gap158[4];
    s32 count;
    Params params;
    u8 other[0x420];
    u8 a[0xE0], b[0xE0], c[0xE0];
};

extern "C" {
void func_001043E8(boss_Laser_006A48B8 *, s32, u8);
void func_0046C188(boss_Laser_006A48B8 *);
void func_00103DD8(boss_Laser_006A48B8 *);
void func_0010CD9C(void *);
void Entity_kill(boss_Laser_006A48B8 *);
void func_0010D080(void *, s128);
void func_00108D60(void *, s128, s128, s32, Params);

void boss_Laser_006A48B8_doUpdate(boss_Laser_006A48B8 *p)
{
    switch (p->state) {
    case 0: break;
    case 1:
        p->depth = 0.0f;
        func_001043E8(p, 2, 1);
        break;
    case 2:
        func_0046C188(p);
        break;
    case 3:
        p->size -= 2.0f * p->rate;
        if (p->size <= 0.0f) {
            func_00103DD8(p);
            func_0010CD9C(p->a);
            func_0010CD9C(p->b);
            func_0010CD9C(p->c);
            Entity_kill(p);
        }
        break;
    }
    func_0010D080(p->a, p->end);
    func_0010D080(p->b, p->start);
    func_0010D080(p->c, p->end);
#ifndef VERSION_SCPS_15096
    p->params.vectors[0] = p->dir;
#endif
    Params copy = p->params;
    func_00108D60(p->other, p->start, p->end, p->count, copy);
    p->scale = Pack(p->size, p->size, p->depth * 0.1f, 0.0f);
}
}
