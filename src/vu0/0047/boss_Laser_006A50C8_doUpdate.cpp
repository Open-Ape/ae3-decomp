#include "common.h"

typedef int v4si __attribute__((vector_size(16)));
typedef float Vec __attribute__((vector_size(16)));

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 Pack(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the lower words of the first pair. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the upper pair separately. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* The hit record, position and direction are inferred from the segment query. */
struct Hit { s128 point, normal; u8 gap[0xC], hit; };
struct Lane { s128 *vector; s32 index; };
struct boss_Laser_006A50C8 {
    u8 pad[0x58];
    s32 state;
    u8 gap5C[0xA4];
    Vec direction;
    s128 scale;
    f32 dt;
    Vec start, end;
    f32 width, distance, speed;
    u8 gap15C[0x64];
    u8 a[0xE0], b[0xE0], c[0xE0];
};

/* matching device: -mvu0-use-vf1-vf31 keeps both endpoint calculations in vector registers. */
static inline Vec Endpoint(boss_Laser_006A50C8 *p)
{
    Vec v = p->direction;
    Vec offset = __builtin_mips5900_vmulf(15, v, p->distance, v);
    return __builtin_mips5900_vadd(15, p->start, offset, p->start);
}

extern "C" {
Hit func_0029023C(s128, s128, void *, s32, s32);
void func_0044BDCC(s128 **, s128 *, s32);
f32 func_0044BD5C(u128, s32);
void func_0044BEC0(Hit *);
void func_0010D0BC(void *, s128);
void func_0010D080(void *, s128);
void func_00103DD8(void *);
void func_0010CD9C(void *);
void Entity_kill(void *);

void boss_Laser_006A50C8_doUpdate(boss_Laser_006A50C8 *p)
{
    switch (p->state) {
    case 0:
        break;
    case 1: {
        f32 dt = p->dt;
        p->distance += p->speed * dt;
        p->end = Endpoint(p);
        Hit hit = func_0029023C((s128)p->start, (s128)p->end, p, 0, 0);
        /* matching device: group the lane reference and its aligned point to preserve argument order. */
        struct LaneSample { Lane lane; s128 point; } sample;
        if (hit.hit) {
            sample.point = hit.point;
            func_0044BDCC(&sample.lane.vector, &sample.point, 3);
            p->distance *= func_0044BD5C(*sample.lane.vector, sample.lane.index);
            p->end = Endpoint(p);
            func_0010D0BC(p->c, hit.normal);
        }
        func_0044BEC0(&hit);
        break;
    }
    case 2:
        p->width -= p->dt * 2.0f;
        if (p->width <= 0.0f) {
            func_00103DD8(p);
            func_0010CD9C(p->a);
            func_0010CD9C(p->b);
            func_0010CD9C(p->c);
            Entity_kill(p);
        }
        break;
    }
    func_0010D080(p->a, (s128)p->end);
    func_0010D080(p->b, (s128)p->start);
    func_0010D080(p->c, (s128)p->end);
    p->scale = Pack(p->width, p->width, p->distance * 0.1f, 0.0f);
}
}
