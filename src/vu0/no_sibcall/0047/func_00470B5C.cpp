#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations; -fno-optimize-sibling-calls keeps the
   common return. */
typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

static inline s128 pack(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    /* matching device: pair the scalar words before packing all four lanes. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw((Words)zw, (Words)xy);
}

/* The rows are copied in 128-bit registers, so the transform reads them back without loads. */
struct Matrix {
    s128 x, y, z, w;
    Matrix() {}
    Matrix(const Matrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* Inferred from the state dispatch, the turn towards the player and the two distance tests. */
struct Actor {
    u8 pad[0x60];
    s32 state;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 paused;
    u8 gap79[0x67];
    void *model;
    u8 gapE4[12];
    s128 position, direction;
    u8 gap110[16];
    f32 dt;
    u8 gap124[0x440];
    f32 duration, distance;
    u8 gap56C[0xE38];
    bool moving, turning;
    u8 gap13A6[0x92];
    f32 angle;
};

extern "C" {
extern u8 D_00698E48[];
extern const char D_006BE810[], D_006BE830[];
s32 func_0036F508(void *, s32, s32);
void func_0010EFE0(void *, const char *);
void func_00104470(Actor *, s32);
void func_001043E8(Actor *, s32, u8);
s32 func_0047439C(Actor *, const char *);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
void func_00441F40(Matrix *);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
s128 func_0044BD3C(f32, f32, f32, f32);
f32 func_001044B8(Actor *, s32);
f32 func_001062DC(s128);
}

static inline Matrix rotateY(f32 angle)
{
    Matrix m;
    func_00441F40(&m);
    f32 s = func_0036DA14(angle);
    f32 c = func_0036DBF4(angle);
    s128 x = pack(c, 0.0f, -s, 0.0f), y = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f),
         z = func_0044BD3C(s, 0.0f, c, 0.0f), w = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    m.x = x;
    m.y = y;
    m.z = z;
    m.w = w;
    return Matrix(m);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    s128 a = m.x, b = m.y, c = m.z, d = m.w;
    Vec t = __builtin_mips5900_vmulbc(15, (Vec)a, v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)b, v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (Vec)c, v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (Vec)d, v, 8, t);
}

static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline void advance(Actor *p, Vec v)
{
    Vec step = scale(v, p->dt);
    Vec position = __builtin_mips5900_vadd(15, (Vec)p->position, step, (Vec)p->position);
    p->position = (s128)position;
}
static inline void advance2(Actor *p, Vec v, f32 speed)
{
    Vec step = scale(scale(v, speed), p->dt);
    Vec position = __builtin_mips5900_vadd(15, (Vec)p->position, step, (Vec)p->position);
    p->position = (s128)position;
}
static inline bool near(Actor *p) { return func_001062DC(p->position) < p->distance; }

extern "C" void func_00470B5C(Actor *p)
{
    s32 state = -1;
    if (!p->paused && !(p->timer > 0.0f))
        state = p->state;
    switch (state) {
    case 0:
        if (!func_0036F508(D_00698E48, 0, 2)) {
            p->angle = 1.5707964f;
            func_0010EFE0(p->model, D_006BE810);
        } else {
            p->angle = -1.5707964f;
            func_0010EFE0(p->model, D_006BE830);
        }
        func_00104470(p, 1);
        p->moving = 1;
        break;
    case 1: {
        f32 turn = p->dt * 2.0f;
        p->direction = func_0010694C(p->direction, func_001063BC(p->position), turn);
        /* matching device: set the walking speed before the rotation, which orders the vector loads. */
        f32 speed = 15.0f;
        Vec step = scale(scale(transform(rotateY(p->angle), (Vec)p->direction), speed), p->dt);
        Vec position = __builtin_mips5900_vadd(15, (Vec)p->position, step, (Vec)p->position);
        p->position = (s128)position;
        if (func_001044B8(p, 1) > p->duration)
            func_00104470(p, 1);
        if (near(p))
            func_00104470(p, 1);
        break;
    }
    case 2:
        p->moving = 0;
        p->turning = 0;
        func_001043E8(p, func_0047439C(p, 0), 1);
        break;
    }
}
