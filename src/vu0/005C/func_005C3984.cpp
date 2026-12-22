/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: read the VU zero and unit lanes from vf0. */
register Vec unit asm("vf0");

union Quad { s128 q; Vec v; };
struct Name { s128 a, b; };
struct Handle { s32 word[4]; };
struct Rows { Vec row[4]; };
struct Matrix : Rows {
    Matrix();
};
struct Hit {
    Vec point, normal;
    u8 pad20[0xC];
    bool found;
};
struct Point {
    Vec v;
    Point() {}
};
struct End { Vec pos, speed, accel; };
struct Link {
    const void *vtable;
    bool dead;
    Name name, effect;
    s32 bounces;
    f32 time, length;
    s32 effects;
    End ends[2];
    void *model;
    s32 frames;
    void *sound;
};

extern "C" {
extern f32 D_00635488;
extern const char D_00716610[];
void func_00383BEC(void *);
f32 func_004748AC(Vec, Vec);
void func_0037A538(Vec *, f32);
void func_0029023C(Hit *, Vec, Vec, s32, s32, s32);
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
Vec func_0044C3C8(Vec, f32);
Rows *func_00359E74(Rows *, Vec);
void func_0035AB88(Name *, const char *);
void func_00165578(Handle *, const Name *, Vec);
void func_00378BD4(Link *);
}

static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }

static inline Vec normal(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 length(Vec v) { return __builtin_sqrtf(func_004748AC(v, v)); }

static inline Vec withOne(Vec v)
{
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(1.0f, (s128)v));
    return (Vec)m2c_ee_pcpyld(zw, (s128)v);
}

static inline Vec transform(const Rows &m, Vec v)
{
    Vec t;
    t = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], v, 2, v);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, t, m.row[3], v, 8, v);
}

static inline Vec rotation(Vec axis, f32 angle)
{
    s128 a = (s128)axis;
    /* matching device: keep the axis in an integer register across the call. */
    asm("" : "+r"(a));
    f32 k = func_0036DA14(angle);
    Vec spin = scale((Vec)a, k);
    return func_0044C3C8(spin, func_0036DBF4(angle));
}

static inline bool slow(Link *self)
{
    return length(self->ends[0].speed) < 0.1f && length(self->ends[1].speed) < 0.1f;
}

extern "C" void func_005C3984(Link *self)
{
    self->frames++;
    if (!self->model)
        return;
    self->time += D_00635488;
    if (self->sound)
        func_00383BEC(self->sound);
    for (s32 step = 0; step < 1; step++) {
        Point old[2];
        old[0].v = self->ends[0].pos;
        old[1].v = self->ends[1].pos;
        Vec diff = sub(old[1].v, old[0].v);
        s128 d = (s128)diff;
        /* matching device: keep a separate copy of the difference for the length. */
        asm("" : "+r"(d));
        Vec dir = normal(diff);
        Vec push = scale(dir, (self->length - __builtin_sqrtf(func_004748AC((Vec)d, diff))) * 0.5f);
        func_0037A538(&push, 2.2f);
        self->ends[0].speed = sub(self->ends[0].speed, push);
        self->ends[1].speed = add(self->ends[1].speed, push);
        for (s32 i = 0; i < 2; i++) {
            s32 at = i * sizeof(End);
            Link *l = (Link *)((u8 *)self + at);
            l->ends[0].speed = add(l->ends[0].speed, l->ends[0].accel);
            l->ends[0].pos = add(l->ends[0].pos, l->ends[0].speed);
        }
        for (s32 i = 0; i < 2; i++) {
            Hit hit;
            func_0029023C(&hit, old[i].v, self->ends[i].pos, 0, 0, 0);
            if (hit.found) {
                self->ends[i].pos = hit.point;
                Rows turn;
                Vec q = rotation(hit.normal, 1.5707964f);
                Matrix temp;
                Rows *r = func_00359E74(&temp, q);
                turn.row[0] = r->row[0];
                /* matching device: the empty asms below only add dependences that fix the order of these loads and stores. */
                asm("" : "+r"(r));
                s32 count = self->bounces;
                asm("" : "+r"(count) : "m"(r->row[0]));
                s32 more = count + 1;
                s32 effects = self->effects;
                asm("" : "+r"(r) : "r"(more));
                turn.row[1] = r->row[1];
                self->bounces = more;
                asm("" : "+m"(self->effects) : "m"(r->row[3]));
                turn.row[2] = r->row[2];
                turn.row[3] = r->row[3];
                self->ends[i].speed = transform(turn, withOne(scale(self->ends[i].speed, -0.2f)));
                self->ends[i].pos = add(self->ends[i].pos, self->ends[i].speed);
                if (effects <= 0) {
                    Handle handle;
                    Name name;
                    func_0035AB88(&name, D_00716610);
                    Handle *h = &handle;
                    /* matching device: compute the handle address before the call. */
                    asm("" : "+r"(h));
                    func_00165578(h, &name, self->ends[i].pos);
                    self->effects++;
                }
            }
        }
    }
    if (self->time > 10.0f || slow(self))
        func_00378BD4(self);
}
