#include "common.h"
#include "m2c_ee_packed.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector operations. */
typedef float Vec __attribute__((vector_size(16)));

extern "C" s128 func_0044BD80(s128, s32, f32);

static inline f32 pick(s128 v, s32 lane)
{
    s128 t;
    /* matching device: keep the shift latency before extracting a lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(lane * 4), "r"(v));
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(t));
    return f;
}

struct Point;
struct Lane {
    Point &p;
    s32 index;
    Lane(Point &p, s32 i) : p(p), index(i) {}
    operator f32() const;
    s128 operator=(f32 f) const;
};
struct Point {
    s128 q;
    Lane operator[](s32 i) { return Lane(*this, i); }
};

inline Lane::operator f32() const { return pick(p.q, index); }

inline s128 Lane::operator=(f32 f) const
{
    return p.q = func_0044BD80(p.q, index, f);
}

/* The last lane of the point holds the fraction of the segment that was blocked. */
struct Hit { Point point; Vec normal; u8 gap20[12]; bool hit; };

/* Field names follow the bounce: position, step time, velocity and gravity. */
struct Object {
    u8 pad[0x60];
    s32 step;
    u8 gap64[8];
    f32 timer;
    u8 gap70[8];
    u8 disabled;
    u8 gap79[0x77];
    Point position;
    u8 gap100[0x20];
    f32 dt;
    u8 gap124[0xC];
    Point velocity;
    u8 gap140[0x20];
    u8 started;
    u8 gap161[0x47F];
    f32 gravity;

    s32 activeStep() const
    {
        s32 state = -1;
        if (!disabled && !(timer > 0.0f))
            state = step;
        return state;
    }
};

extern "C" {
void func_0029023C(Hit *, s128, s128, Object *, s32, s32);
void func_00104470(Object *, s32);
s128 func_00108830();
}

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec scaled(Point &v, f32 f)
{
    return scale((Vec)v.q, f);
}

static inline f32 dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 f;
    /* matching device: extract the product sum from the low lane. */
    asm("sll %0,%1,0" : "=r"(f) : "r"((s128)d));
    return f;
}

static inline f32 fraction(Point point)
{
    return point[3];
}

extern "C" void func_0046BA10(Object *p)
{
    switch (p->activeStep()) {
    case -1:
        break;
    case 0: {
        Vec top = add((Vec)func_00108830(), (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, -1.0f, 0.0f));
        p->position.q = (s128)top;
        p->position[1] = 150.0f;
        p->velocity.q = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        func_00104470(p, 1);
        break;
    }
    case 1: {
        Vec velocity = (Vec)(p->velocity[1] = p->velocity[1] - p->gravity * p->dt * 0.5f);
        Vec old = (Vec)p->position.q;
        Vec moved = add(old, scale(velocity, p->dt));
        p->position.q = (s128)moved;
        Hit hit;
        func_0029023C(&hit, (s128)old, (s128)moved, p, 0, 0);
        if (hit.hit) {
            /* The fraction is read through a selector on a copy of the point, as in Lane. The two are filled by hand
               here because their stores interleave with the vector arithmetic. */
            Point blocked;
            struct { Point *p; s32 index; } lane;
            Vec back = scaled(p->velocity, -0.5f);
            Vec point = (Vec)hit.point.q;
            Vec step = scale(back, p->dt);
            lane.p = &blocked;
            /* matching device: the volatile stores keep the velocity before the copy of the point. */
            *(volatile s128 *)&p->velocity = (s128)back;
            f32 rest = 1.0f - pick((s128)point, 3);
            Vec landed = add(point, scale(step, rest));
            /* matching device: extend the sum around the copy, so the point is allocated to vf1. */
            asm("" : "+j"(landed));
            *(volatile Vec *)&blocked = point;
            asm("" : "+j"(landed));
            p->position.q = (s128)landed;
            lane.index = 3;
        }
        break;
    }
    }
}

extern "C" void func_0046BC08(Object *p)
{
    switch (p->activeStep()) {
    case -1:
        break;
    case 0:
        p->started = 1;
        p->velocity.q = m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 0.0f);
        func_00104470(p, 1);
        break;
    case 1: {
        Vec velocity = (Vec)(p->velocity[1] = p->velocity[1] - p->gravity * p->dt * 0.5f);
        s128 from = p->position.q;
        Vec old = (Vec)from;
        Vec moved = add((Vec)from, scale(velocity, p->dt));
        p->position.q = (s128)moved;
        Hit hit;
        func_0029023C(&hit, from, (s128)moved, p, 0, 0);
        if (hit.hit) {
            velocity = (Vec)p->velocity.q;
            Vec landed = add(old, scale(scale(velocity, 1.0f - fraction(hit.point)), p->dt));
            Vec up = (Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
            Vec bounced = scale(add(velocity, scale(up, dot(hit.normal, velocity) * -2.0f)), 0.95f);
            p->position.q = (s128)landed;
            p->velocity.q = (s128)bounced;
        }
        break;
    }
    }
}
