#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* One lane of a vector. The record stays on the stack while its lane is read or replaced. */
struct Lane {
    s128 *vec;
    s32 index;
    Lane(s128 *v, s32 i) : vec(v), index(i) {}
};

static inline f32 read(s128 q, s32 index)
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(index * 4), "r"(q));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

/* matching device: pack each pair of scalar words before combining the halves. */
static inline s128 vec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline s128 advance(s128 position, s128 velocity, f32 dt)
{
    Vec step = __builtin_mips5900_vmulf(15, (Vec)velocity, dt, (Vec)velocity);
    Vec moved = __builtin_mips5900_vadd(15, (Vec)position, step, (Vec)position);
    return (s128)moved;
}

/* Inferred from the state and timer tests common to these handlers. */
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    bool blocked;
    u8 gap79[0x67];
    void *model;
    u8 gapE4[12];
    s128 position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[12];
    s128 velocity;
};

extern "C" {
extern const char D_006C2318[], D_006C2330[];
void func_0010EFE0(void *, const char *);
void func_00104470(Object *, s32);
void func_001043E8(Object *, s32, u8);
s128 func_0044BD80(s128, s32, f32);
}

extern "C" void func_0048DD94(Object *p)
{
    s32 step = -1;
    /* matching device: the lane records take these two addresses, formed before the switch. */
    s128 *velocity = &p->velocity;
    s128 *position = &p->position;
    if (!p->blocked && !(p->timer > 0.0f))
        step = p->step;
    switch (step) {
    case 0:
        p->velocity = vec4(0.0f, 0.0f, 0.0f, 0.0f);
        p->position = vec4(0.0f, 100.0f, 400.0f, 0.0f);
        func_0010EFE0(p->model, D_006C2318);
        func_00104470(p, 1);
        break;
    case 1: {
        f32 dt = p->dt;
        p->position = advance(p->position, p->velocity, dt);
        Lane dest(velocity, 1);
        Lane source(velocity, 1);
        p->velocity = func_0044BD80(p->velocity, dest.index, read(p->velocity, source.index) - dt * 400.0f);
        Lane height(position, 1);
        if (read(p->position, height.index) <= 0.0f) {
            func_0010EFE0(p->model, D_006C2330);
            func_001043E8(p, 0, 1);
        }
        break;
    }
    case 2:
        break;
    }
}
