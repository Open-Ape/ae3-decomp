#include "common.h"

namespace {

/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
typedef float Vec __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));

/* Layout inferred from the animation accessors, vector blend and sound call. */
struct Matrix { Vec row[4]; };
struct Motion {
    u8 pad[0x24];
    f32 length;
    u8 pad28[8];
    f32 time;
};
struct Node { u8 pad[0x148]; Motion *motion; };
struct Scene { u8 pad[8]; Node *node; };
struct Model { u8 pad[0x10]; s32 mode; };
struct Body {
    u8 pad[4];
    Model *model;
    u8 pad8[0x3D0 - 8];
    Body *sound;
    u8 pad3D4[0x7C0 - 0x3D4];
    f32 speed;
    bool moving() const { return speed != 0.0f; }
};
struct State {
    u8 pad[0x20];
    Body *body;
    u8 pad24[0x34 - 0x24];
    f32 elapsed;
    f32 previous;
    Vec direction;
    Vec blend;
};
struct Query { s32 kind; f32 range; s32 flags; };

static inline Vec setW(s128 v, f32 w)
{
    Words zw;
    /* matching device: pack the scalar with Z before restoring the low pair. */
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    zw = __builtin_mips5900_prot3w(zw);
    return (Vec)__builtin_mips5900_pcpyld((Pair)zw, (Pair)v);
}

static inline Vec transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, v);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[1], v, 2, a);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[2], v, 4, a);
    return __builtin_mips5900_vmaddbc(15, a, m.row[3], v, 8, a);
}

static inline Vec normalize(Vec v)
{
    /* matching device: vf0.w supplies the numerator 1 for the reciprocal square root. */
    register Vec one asm("vf0");
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(one, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inv, d);
}

static inline f32 magnitude(f32 v)
{
    /* matching device: take the absolute value after scaling the threshold. */
    __asm__("abs.s %0,%1" : "=f"(v) : "f"(v));
    return v;
}

static inline f32 low(Vec v)
{
    f32 x;
    /* matching device: transfer the low word of the packed vector to a scalar. */
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

}

extern "C" {
void func_00345570(Body *, f32);
Scene *func_00344D90(Body *);
s32 func_003439A0(Body *, s32);
Matrix *func_00344E88(Body *);
void func_00441F40(Matrix *);
Matrix *func_00359F44(Matrix *, const Matrix *);
s128 func_0034526C(Body *);
f32 func_00335750(f32, f32);
void func_00349B50(Body **, const char *);
void *func_0033CD88(Body *, s32);
s32 func_0033F41C(Body *, Query *);
extern const char D_0070E8A0[];
extern f32 D_00635488;
}

extern "C" s32 func_0059ABA0(State *self)
{
    Body *body = self->body;
    f32 zero = 0.0f;
    if (!body->moving())
        func_00345570(body, zero);

    Node *node = func_00344D90(body)->node;
    f32 length = node->motion->length;
    s32 active = func_003439A0(body, 4);
    Matrix inverse, temp;
    if (active) {
        Matrix *base = func_00344E88(body);
        func_00441F40(&temp);
        inverse = *func_00359F44(&temp, base);
        Vec v = setW(func_0034526C(body), zero);
        Vec rotated = transform(inverse, v);
        /* One variable for the squared length and the direction: set several times, it is
         * allocated by the global pass, so the direction takes the register of the square. */
        Vec dir = __builtin_mips5900_vmul(15, rotated, rotated, rotated);
        dir = __builtin_mips5900_vaddbc(11, dir, dir, 2, dir);
        dir = __builtin_mips5900_vaddbc(15, dir, dir, 4, dir);
        /* matching device: vf0.w supplies 1. */
        register Vec unitW asm("vf0");
        f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unitW, 8, dir, 1));
        dir = __builtin_mips5900_vmulf(15, rotated, inv, dir);
        self->direction = dir;
        Vec a = __builtin_mips5900_vmulf(15, dir, 0.5f, dir);
        Vec b = __builtin_mips5900_vmulf(15, self->blend, 0.5f, self->blend);
        self->blend = __builtin_mips5900_vadd(15, a, b, a);
    } else {
        self->previous = -1.0f;
    }

    Vec unit = normalize(self->blend);
    f32 x = low(unit);
    f32 z = low((Vec)__builtin_mips5900_pcpyud((Pair)unit, (Pair)(s128)0));
    f32 angle = func_00335750(-z, x);
    f32 time = length * (angle + 3.1415927f) * 0.15915494f;
    node->motion->time = time;
    if (active && length * 0.1f < magnitude(self->previous - time))
        func_00349B50(&body->sound, D_0070E8A0);
    self->previous = time;
    if (func_003439A0(body, 4))
        self->elapsed = 0.0f;
    f32 *elapsed = &self->elapsed;
    *elapsed += D_00635488;
    if (self->elapsed >= D_00635488 * 20.0f || func_003439A0(body, 2) || body->model->mode != 4)
        return (s32)func_0033CD88(body, 8);

    Query query;
    query.kind = 0x30;
    query.range = -1.0f;
    query.flags = 6;
    return func_0033F41C(body, &query);
}
