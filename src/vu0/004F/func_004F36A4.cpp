/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Constructor of a guided shot: looks its tuning up by name, aims it, then starts its model, effects and sound. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int V4 __attribute__((vector_size(16)));
typedef long long V2 __attribute__((vector_size(16)));
struct Matrix;
extern "C" void func_00441F40(Matrix *) throw();
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name {
    s128 a, b;
    Name(int) {} /* left unset */
    Name() { a = 0; b = 0; }
    Name(const char *s);
};
/* matching device: same 32 bytes as Name, held as 64-bit words so it gets its own stack slot. */
struct SetName { long long q[4]; SetName(const char *s); } __attribute__((aligned(16)));

struct Matrix {
    s128 r[4];
    Matrix() throw();
    Matrix(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
    void operator=(const Matrix &m) { r[0] = m.r[0]; r[1] = m.r[1]; r[2] = m.r[2]; r[3] = m.r[3]; }
};
struct Handle { s16 index, id; } __attribute__((packed, aligned(2)));
struct Lane {
    s128 *v;
    s32 i;
    Lane() {}
    Lane(s128 *p, s32 n) { v = p; i = n; }
    Lane(const Lane &o) { v = o.v; i = o.i; }
    void operator=(f32 f);
};
struct Model;

struct Params {
    u8 pad00[0x80];
    Name first;         /* 80 */
    u8 padA0[0x20];
    Name trail;         /* C0 */
    Name model;         /* E0 */
    u8 pad100[0x20];
    Name second;        /* 120 */
    u8 pad140[0x20];
    Name sound;         /* 160 */
    u8 pad180[0x10];
    f32 height, angle, maxTime, minTime, scale; /* 190 */
    u8 pad1A4[0xC];
    f32 maxRate, minRate; /* 1B0 */
};

struct Shot {
    const void *vtable;
    u8 pad04[0x2C];
    s128 center;        /* 30 */
    u8 pad40[0x20];
    s128 position, previous, offset, direction, orientation; /* 60 70 80 90 A0 */
    Matrix matrix;      /* B0 */
    Params *params;     /* F0 */
    Params *copy;
    s32 state[5];       /* F8 */
    u8 source[8], target[8]; /* 10C 114 */
    f32 rate, time;     /* 11C 120 */
    u8 pad124[4];
    s64 id;             /* 128 */
    bool flag;          /* 130 */
    u8 pad131[0x1F];
    Model *model;       /* 150 */
    Handle handle;      /* 154 */
    s32 effect;         /* 158 */
};

extern "C" {
extern const char D_006E9C50[], D_006E9C60[], D_006E9C68[];
extern const void *const D_006AEA80[];
extern s64 D_006A2F28;
extern u8 D_00698E48[];
void func_0020AE70(Shot *, const char *, s32, s32, s32);
void func_0020B2FC(void *, void *);
s32 func_001D5EF8();
void *func_00246F88(const char *, s32);
Params *func_001D5EB4(void *, const Name &);
void func_0035AB88(void *, const char *);
void func_00441F40(Matrix *) throw();
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
s128 func_0044C3C8(s128, f32);
Matrix *func_004585E0(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
s128 func_00359D80();
f32 func_0036DA14(f32);
f32 func_0036DBF4(f32);
f32 func_0036F548(void *, f32, f32);
void *func_00281870();
void *func_0028197C(void *, const SetName &);
Model *func_0027F8CC(void *, const SetName &, const Matrix &, s32);
Handle *func_00238C80(Handle *, s128, const SetName *, s128, f32);
s32 func_00238D48(s128, const SetName *);
}

inline Name::Name(const char *s) { func_0035AB88(this, s); }
inline SetName::SetName(const char *s) { func_0035AB88(this, s); }
inline Matrix::Matrix() throw() { func_00441F40(this); }
inline void Lane::operator=(f32 f)
{
    s128 *p = v;
    *p = func_0044BD80(*p, i, f);
}

static inline s128 bits(Vec v) { return (s128)v; }
static inline Vec vec(s128 v) { return (Vec)v; }
static inline Vec sum(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}
static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, d);
    d = sum(d);
    return __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), v);
}
static inline f32 low(s128 v)
{
    f32 f;
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}
static inline f32 dot(Vec a, Vec b)
{
    f32 f;
    Vec d = sum(__builtin_mips5900_vmul(15, a, b, a));
    /* matching device: read the low word of a quadword register as a float. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(d));
    return f;
}
static inline f32 getY(s128 v)
{
    s128 t;
    /* matching device: shift lane Y into the low word. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(4), "r"(v));
    return low(t);
}
static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec transform(const Matrix &m, Vec v)
{
    Vec t = v;
    t = __builtin_mips5900_vmulbc(15, vec(m.r[0]), v, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, vec(m.r[1]), v, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, vec(m.r[2]), v, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, vec(m.r[3]), v, 8, t);
}
/* Shortest rotation from one unit vector to another. */
static inline s128 between(Vec from, Vec to)
{
    f32 s = dot(from, to) + 1.0f;
    s = __builtin_sqrtf(s + s);
    Vec axis = cross(from, to);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return func_0044C3C8((s128)axis, s * 0.5f);
}
static inline Matrix fromQuat(s128 q)
{
    Matrix r;
    return *func_00359E74(&r, q);
}
static inline Matrix rotation(s128 axis, f32 angle)
{
    Matrix m;
    f32 s = func_0036DA14(angle);
    s128 v = bits(__builtin_mips5900_vmulf(15, (Vec)axis, s, (Vec)axis));
    m = fromQuat(func_0044C3C8(v, func_0036DBF4(angle)));
    return Matrix(m);
}
static inline s32 equal(s128 a, s128 b)
{
    V4 eq = __builtin_mips5900_pceqw((V4)a, (V4)b);
    s32 r;
    /* matching device: gather the four word results into one flag. */
    __asm__("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(r) : "r"(eq));
    return r;
}
static inline bool modelNameIsBlank(Shot *self)
{
    Name blank(0);
    /* matching device: the pin and the empty asm keep the zero in its own register, after the flag. */
    register s128 z __asm__("$11") = 0;
    bool none = false;
    __asm__("" : "+r"(z) : "r"(none));
    blank.a = z;
    blank.b = z;
    /* matching device: read params after the first half of the blank name is stored. */
    __asm__("" : "+m"(self->params) : "m"(blank.a));
    const Params *p = self->params;
    /* matching device: compare with a plain zero, the blank name is all zero. */
    if (equal(p->model.a, (s128)0)) none = equal(p->model.b, (s128)0);
    return none;
}
static inline Matrix translate(s128 t)
{
    Matrix m;
    Vec w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    V2 z = (V2)(s128)0;
    V2 r3 = __builtin_mips5900_pcpyud(z, (V2)__builtin_mips5900_prot3w((V4)unit));
    s128 y = (s128)__builtin_mips5900_pcpyud(r3, z);
    m.r[3] = bits(w);
    m.r[1] = y;
    m.r[0] = m2c_ee_prot3w(m.r[1]);
    m.r[2] = m2c_ee_prot3w(m.r[0]);
    return Matrix(m);
}
static inline Matrix scaling(f32 s)
{
    Matrix m;
    return *(Matrix *)func_004585E0(&m, func_0044BD3C(s, s, s, 0.0f));
}
static inline Matrix mul(const void *a, const void *b)
{
    Matrix r;
    func_00441F70(&r, (const Matrix *)a, (const Matrix *)b);
    return r;
}
static inline void *group() { void *o = func_00281870(); return func_0028197C(o, SetName(D_006E9C50)); }

extern "C" void func_004F36A4(Shot *self, s32 owner, const char *key, s128 position, s128 direction, void *source,
                              void *target)
{
    /* matching device: the address is taken before the first call. */
    s128 *offs = &self->offset;
    func_0020AE70(self, D_006E9C60, sizeof(Shot), owner, 7);
    self->vtable = D_006AEA80;
    func_00441F40(&self->matrix);
    self->state[0] = 0;
    self->state[1] = 0;
    self->state[2] = 0;
    self->state[3] = 0;
    self->state[4] = 0;
    func_0020B2FC(self->source, source);
    func_0020B2FC(self->target, target);
    self->effect = 0;
    self->handle.index = -1;
    self->handle.id = -1;
    s64 id = D_006A2F28++;
    self->id = id;
    void *table = func_00246F88(D_006E9C68, func_001D5EF8());
    self->params = func_001D5EB4(table, Name(key));
    self->copy = 0;
    self->previous = position;
    self->position = position;
    self->direction = bits(normalize((Vec)direction));
    /* matching device: the lane number is set before the next call. */
    s32 one = 1;
    s128 axis = func_00359D80();
    {
        Matrix turn = rotation(axis, self->params->angle * 0.01745329f * 0.5f);
        self->direction = bits(transform(turn, vec(self->direction)));
    }
    self->orientation = between((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), vec(self->direction));
    {
        Matrix t = fromQuat(self->orientation);
        self->matrix.r[0] = t.r[0]; self->matrix.r[1] = t.r[1]; self->matrix.r[2] = t.r[2]; self->matrix.r[3] = t.r[3];
    }
    self->rate = func_0036F548(D_00698E48, self->params->minRate, self->params->maxRate);
    self->offset = self->position;
    {
        Lane a(offs, one);
        Lane b(a);
        b = getY(self->position) + self->params->height;
    }
    self->time = func_0036F548(D_00698E48, self->params->minTime, self->params->maxTime);
    /* matching device: empty asm keeps the blank name after the store of time. */
    __asm__("");
    if (modelNameIsBlank(self)) {
        self->model = 0;
    } else {
        self->model = func_0027F8CC(group(), SetName((const char *)&self->params->model),
                                    mul(&mul(&translate(self->position), &self->matrix), &scaling(self->params->scale)), 0);
    }
    self->center = self->position;
    {
        SetName name = *(const SetName *)&self->params->first;
        Handle out;
        func_00238C80(&out, self->position, &name, self->direction, self->params->scale);
        name = *(const SetName *)&self->params->second;
        func_00238D48(self->position, &name);
        name = *(const SetName *)&self->params->trail;
        func_00238C80(&out, self->position, &name, self->direction, self->params->scale);
        self->handle = out;
        SetName sound = *(const SetName *)&self->params->sound;
        self->effect = func_00238D48(self->position, &sound);
    }
    self->flag = false;
}
