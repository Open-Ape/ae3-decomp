#include "common.h"

/* matching device: -mvu0-use-vf1-vf31 enables the vector calculations. */
typedef float Vec __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));
typedef short v8hi __attribute__((vector_size(16)));
typedef long long v2di __attribute__((vector_size(16)));

/* matching device: vf0 supplies the constant basis vector. */
register Vec unit asm("vf0");

struct Matrix {
    Vec row[4];
    Matrix() {}
    Matrix(const Matrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
    }
};

/* Compare four packed words and reduce the mask to a single flag. */
static inline s32 Equal(s128 a, s128 b)
{
    v4si mask = __builtin_mips5900_pceqw((v4si)a, (v4si)b);
    s128 packed = (s128)__builtin_mips5900_ppach((v8hi)(s128)0, (v8hi)mask);
    s64 differs;
    /* matching device: invert the packed mask with the 64-bit NOR. */
    asm("nor %0,$0,%1" : "=r"(differs) : "r"(packed));
    /* matching device: the EE compiler reads both views of t7 as one register.
       A C++ narrowing cast inserts two shifts after the zero test. */
    register s64 wide asm("t7") = differs == 0;
    register s32 flag asm("t7");
    return flag;
}

struct Name {
    /* matching device: a word view lets the name copy wait for the scale address
       without also delaying the independent quadword read of the position. */
    union { s128 lo; s32 firstWord; };
    s128 hi;
    Name() : lo(0), hi(0) {}
    bool operator==(const Name &n) const { return Equal(lo, n.lo) && Equal(hi, n.hi); }
};

struct Handle {
    u16 id, generation;
    Handle() {}
    Handle(s32 i) : id(i), generation(i) {}
    inline Handle(Name name, s128 position, s128 size, s128 direction);
};

/* Inferred projectile layout. The update shares its dispatch table, position,
   velocity and parameter pointer with the draw and contact handlers. */
struct Params {
    u8 pad[0xC0];
    Name endEffect;
    Name trailEffect;
    u8 pad100[0xA0];
    f32 radius;
    u8 pad1A4[0x18];
    f32 angleRate;
};

struct Object {
    u8 pad[0x60];
    s128 position, previous, direction, velocity;
    u8 padA0[0x10];
    f32 remaining, angle;
    Params *params;
    u8 padBC[12];
    s32 state;
    u8 padCC[8];
    bool stopped;
    u8 padD5[11];
    s128 normal;
    u8 padF0[4];
    s32 filter;
    u8 padF8[0x18];
    s128 offset;
    void *model;
    Handle handle;
};

struct Hit {
    s128 point, normal;
    u8 pad20[12];
    bool hit;
};

/* matching device: the 1.0f of this file's constant pool, by its address, so that the address can be formed ahead of the load. */
extern "C" const f32 D_006BB9D8;
extern "C" {
extern f32 D_00635488;
extern Matrix D_0072DD10, D_0072DD50;
extern Vec D_0072DD90;
extern f32 D_0072DDA0;
void func_0020AF68(void *);
s128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044BD80(u128, s32, f32);
s128 func_0044C3C8(s128, f32);
void *func_00165494(void *, s128 *, s128, s128, s128);
void func_00441F40(void *);
Matrix *func_00359E74(Matrix *, Vec);
/* matching device: Handle names the two u16 fields called Pos in the validity check. */
s32 func_001651E4(Handle *);
/* matching device: pass the direction as the packed word of Vec4 and use
   vector rows for the same four-quadword matrix layout. */
void func_0015E104(Matrix *, s128, u128);
void *func_001652A8(u16 *);
/* matching device: the effect returned by the handle lookup is opaque here. */
void func_0015DF6C(void *, void *);
void func_0028FFB0(Hit *, Vec, Vec, s32, f32, s32, s32);
s128 func_00108830();
/* matching device: the two Vec arguments travel as packed quadwords here,
   keeping the heading available across the cosine test. */
f32 func_00107000(s128, s128);
}

/* matching device: the compiler rejects a direct cast of an inlined vector result. */
static inline s128 Bits(Vec v) { return (s128)v; }

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read the low word as a scalar. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline s128 WithW(s128 v, f32 w)
{
    s128 t;
    /* matching device: set W while preserving the first three lanes. */
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    return (s128)__builtin_mips5900_pcpyld((v2di)__builtin_mips5900_prot3w((v4si)t), (v2di)v);
}

static inline f32 GetW(s128 v)
{
    return Low((s128)__builtin_mips5900_prot3w((v4si)__builtin_mips5900_pcpyud((v2di)v, (v2di)(s128)0)));
}

static inline s128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy, zw;
    /* matching device: pack the low two float words. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: pack the high two float words. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec Scale(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline Vec Add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }

static inline Vec Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 Length(Vec v) { return __builtin_sqrtf(Low(Bits(Dot(v, v)))); }

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec a = __builtin_mips5900_vmulbc(15, m.row[0], v, 1, m.row[0]);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[1], v, 2, m.row[1]);
    a = __builtin_mips5900_vmaddbc(15, a, m.row[2], v, 4, m.row[2]);
    return __builtin_mips5900_vmaddbc(15, a, m.row[3], v, 8, m.row[3]);
}

static inline Vec Normalize4(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    /* matching device: reduce the four squares into W with the VU accumulator. */
    asm("vmulax.xyzw ACC,vf0,%0x\n\tvmadday.xyzw ACC,vf0,%0y\n\t"
        "vmaddaz.xyzw ACC,vf0,%0z\n\tvmaddw.xyzw %0,vf0,%0w" : "+j"(d));
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 8));
    return __builtin_mips5900_vmulf(15, v, inv, v);
}

/* The quaternion that turns one unit direction into another. */
static inline s128 Between(Vec a, Vec b)
{
    f32 s = __builtin_sqrtf((Low(Bits(Dot(a, b))) + 1.0f) * 2.0f);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return func_0044C3C8(Bits(Scale(axis, 1.0f / s)), s * 0.5f);
}

static inline Matrix Rotation(s128 q)
{
    Matrix m;
    func_00441F40(&m);
    return *func_00359E74(&m, (Vec)q);
}

inline Handle::Handle(Name name, s128 position, s128 size, s128 direction)
{
    func_00165494(this, &name.lo, position, size, direction);
}

static inline Handle Effect(Name name, s128 position, s128 direction, f32 scale = 1.0f)
{
    if (name == Name())
        return Handle(-1);

    Handle h(name, position, func_0044BD3C(scale, scale, scale, 0.0f), direction);
    return Handle(h);
}

struct Lane {
    s128 *const value;
    const s32 index;
    Lane(s128 *v, s32 i) : value(v), index(i) {}
    void operator=(f32 f)
    {
        s128 *v = value;
        *v = func_0044BD80(*v, index, f);
    }
};

static inline bool Facing(s128 a, s128 b) { return func_00107000(a, b) > D_0072DDA0; }

extern "C" void func_00459BB8(Object *self)
{
    f32 delta = D_00635488;
    self->remaining -= delta;
    if (self->remaining <= 0.0f) {
        s128 position = Bits(Transform(D_0072DD10, (Vec)WithW(self->position, 1.0f)));
        s128 direction = Bits(Transform(D_0072DD10, (Vec)WithW(self->direction, 0.0f)));
        func_0020AF68(self);
        Effect(self->params->endEffect, position, direction);
        self->state = 1;
        return;
    }

    Hit hit;
    func_0028FFB0(&hit, Transform(D_0072DD10, (Vec)WithW(self->previous, 1.0f)),
                  Transform(D_0072DD10, (Vec)WithW(self->position, 1.0f)), self->filter, self->params->radius, 3, 0);
    if (hit.hit) {
        self->stopped = true;
        self->position = hit.point;
        self->normal = hit.normal;
        return;
    }

    self->angle += self->params->angleRate * delta;
    Vec step = Scale((Vec)self->velocity, delta);
    Vec position = (Vec)self->position;
    self->previous = (s128)position;
    self->position = Bits(Add(position, step));

    /* Aim above the target, then steer in world space without changing speed. */
    Vec target;
    Vec offset;
    Vec aim;
    Vec up;
    Vec shift;
    Vec base;
    Vec place;
    Vec facing;
    /* matching device: the heading stays in vf3, which leaves vf8 for the aim. */
    register Vec heading asm("vf3");
    target = (Vec)func_00108830();
    up = (Vec)MakeVec4(0.0f, 15.0f, 0.0f, 0.0f);
    target = __builtin_mips5900_vadd(15, target, up, unit);
    shift = (Vec)self->offset;
    target = __builtin_mips5900_vadd(15, target, shift, unit);
    base = D_0072DD90;
    target = __builtin_mips5900_vadd(15, target, base, unit);
    /* matching device: spelling out both transforms here avoids the argument
       copies that would merge the point and heading registers. */
    Vec point = (Vec)WithW(self->position, 1.0f);
    {
        Vec a = __builtin_mips5900_vmulbc(15, D_0072DD10.row[0], point, 1, unit);
        a = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[1], point, 2, unit);
        a = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[2], point, 4, unit);
        place = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[3], point, 8, unit);
    }
    offset = __builtin_mips5900_vsub(15, target, place, unit);
    /* matching device: the target is still live here, so the offset gets its own register. */
    asm("" : "+j"(offset) : "j"(target));
    aim = __builtin_mips5900_vmul(15, offset, offset, unit);
    aim = __builtin_mips5900_vaddbc(11, aim, aim, 2, aim);
    aim = __builtin_mips5900_vaddbc(15, aim, aim, 4, unit);
    /* matching device: the transformed position is still live here. */
    asm("" : "+j"(aim) : "j"(place));
    aim = __builtin_mips5900_vmulf(15, offset,
                                  __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, aim, 1)), unit);
    s128 bits = Bits(aim);
    heading = (Vec)WithW(self->direction, 0.0f);
    {
        Vec a = __builtin_mips5900_vmulbc(15, D_0072DD10.row[0], heading, 1, unit);
        a = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[1], heading, 2, unit);
        a = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[2], heading, 4, unit);
        facing = __builtin_mips5900_vmaddbc(15, a, D_0072DD10.row[3], heading, 8, unit);
    }
    s128 direction = Bits(facing);
    Vec square = __builtin_mips5900_vmul(15, offset, offset, unit);
    square = __builtin_mips5900_vaddbc(11, square, square, 2, square);
    square = __builtin_mips5900_vaddbc(15, square, square, 4, unit);
    if (__builtin_sqrtf(Low(Bits(square))) > 600.0f && Facing(bits, direction)) {
        s128 q = Between((Vec)direction, aim);
        q = WithW(q, GetW(q) * 0.98f);
        Matrix turn = Rotation(Bits(Normalize4((Vec)q)));
        Vec turned = Transform(D_0072DD50, Transform(turn, (Vec)direction));
        f32 speed = Length((Vec)self->velocity);
        self->direction = Bits(turned);
        self->velocity = Bits(Scale(turned, speed));
    }

    /* matching device: keep the parameter pointer in t4 for both halves of the trail name. */
    register Params *params asm("t4") = self->params;
    /* matching device: form the full scale address before loading the position. */
    register const f32 *amount asm("t6") = &D_006BB9D8;
    s128 at = self->position;
    s32 *word = &params->trailEffect.firstWord;
    /* matching device: leave a scheduling slot for the high pair of the up vector. */
    asm("" : "+r"(amount));
    /* matching device: let the empty-name test initialize its flag before the low pair. */
    asm("" : "+r"(amount));
    /* matching device: make the name copy wait for the full address, keeping
       the position load independent. No part of the name is changed. */
    asm("" : "+r"(amount), "+m"(*word));
    f32 one = *amount;
    s128 upward = MakeVec4(0.0f, one, 0.0f, 0.0f);
    Effect(params->trailEffect, at, upward, one);

    if (func_001651E4(&self->handle)) {
        Lane(&self->position, 3) = 1.0f;
        Matrix pose;
        func_00441F40(&pose);
        func_0015E104(&pose, self->direction, self->position);
        func_0015DF6C(func_001652A8(&self->handle.id), &pose);
    }
}
