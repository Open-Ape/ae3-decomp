/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
/* Constructor of a guided shot: looks its tuning up by name, aims it, then starts its model, effects and sound. */
#include "m2c_ee_packed.h"
#include "game/entity/MissileEntity.h"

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

extern "C" {
extern const char D_006E9C50[], D_006E9C60[], D_006E9C68[];
extern const void *const MissileEntity_vtable[];
extern s64 D_006A2F28;
extern u8 D_00698E48[];
void Entity_construct_base(MissileEntity *, const char *, s32, s32, s32);
void EntityHandle_constructOrEmpty(void *, void *);
s32 func_001D5EF8();
void *func_00246F88(const char *, s32);
MissileEntityParams *func_001D5EB4(void *, const Name &);
void Octaword_fromText(void *, const char *);
void func_00441F40(Matrix *) throw();
void func_00441F70(Matrix *, const Matrix *, const Matrix *);
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0044BD80(s128, s32, f32);
s128 func_0044C3C8(s128, f32);
Matrix *func_004585E0(Matrix *, s128);
Matrix *func_00359E74(Matrix *, s128);
s128 func_00359D80();
f32 fastSin(f32);
f32 fastCos(f32);
f32 func_0036F548(void *, f32, f32);
void *func_00281870();
void *func_0028197C(void *, const SetName &);
Model *func_0027F8CC(void *, const SetName &, const Matrix &, s32);
Handle *func_00238C80(Handle *, s128, const SetName *, s128, f32);
s32 func_00238D48(s128, const SetName *);
}

inline Name::Name(const char *s) { Octaword_fromText(this, s); }
inline SetName::SetName(const char *s) { Octaword_fromText(this, s); }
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
    f32 s = fastSin(angle);
    s128 v = bits(__builtin_mips5900_vmulf(15, (Vec)axis, s, (Vec)axis));
    m = fromQuat(func_0044C3C8(v, fastCos(angle)));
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
static inline bool modelNameIsBlank(MissileEntity *self)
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
    const MissileEntityParams *p = self->params;
    /* matching device: compare with a plain zero, the blank name is all zero. */
    if (equal(((const Name &)p->model).a, (s128)0)) none = equal(((const Name &)p->model).b, (s128)0);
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

/* matching device: (s128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void MissileEntity_construct(MissileEntity *self, s32 owner, const char *key, s128 position,
                                        s128 direction, void *target, void *source)
{
    /* matching device: the address is taken before the first call. */
    s128 *offs = (s128 *)&self->goal;
    Entity_construct_base(self, D_006E9C60, sizeof(MissileEntity), owner, 7);
    *(const void *const **)self = MissileEntity_vtable;
    func_00441F40((Matrix *)self->rotation);
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    EntityHandle_constructOrEmpty(&self->target, target);
    EntityHandle_constructOrEmpty(&self->source, source);
    self->sound = 0;
    ((Handle *)self->trail)->index = -1;
    ((Handle *)self->trail)->id = -1;
    s64 id = D_006A2F28++;
    self->serial = id;
    void *table = func_00246F88(D_006E9C68, func_001D5EF8());
    self->params = func_001D5EB4(table, Name(key));
    self->ownParams = 0;
    self->previous = (simd::Vector)position;
    (s128 &)self->location = position;
    self->direction = normalize((Vec)direction);
    /* matching device: the lane number is set before the next call. */
    s32 one = 1;
    s128 axis = func_00359D80();
    {
        Matrix turn = rotation(axis, self->params->spread * 0.01745329f * 0.5f);
        self->direction = transform(turn, vec((s128)self->direction));
    }
    self->orientation = (simd::Vector)between((Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 0.0f), vec((s128)self->direction));
    {
        Matrix t = fromQuat((s128)self->orientation);
        ((Matrix *)self->rotation)->r[0] = t.r[0];
        ((Matrix *)self->rotation)->r[1] = t.r[1];
        ((Matrix *)self->rotation)->r[2] = t.r[2];
        ((Matrix *)self->rotation)->r[3] = t.r[3];
    }
    self->speed = func_0036F548(D_00698E48, self->params->minSpeed, self->params->maxSpeed);
    (s128 &)self->goal = (s128)self->location;
    {
        Lane a(offs, one);
        Lane b(a);
        b = getY((s128)self->location) + self->params->height;
    }
    self->timeLeft = func_0036F548(D_00698E48, self->params->minTime, self->params->maxTime);
    /* matching device: empty asm keeps the blank name after the store of time. */
    __asm__("");
    if (modelNameIsBlank(self)) {
        self->model = 0;
    } else {
        self->model = func_0027F8CC(group(), SetName((const char *)&self->params->model),
                                    mul(&mul(&translate((s128)self->location), (Matrix *)self->rotation),
                                        &scaling(self->params->scale)), 0);
    }
    (s128 &)self->position = (s128)self->location;
    {
        SetName name = *(const SetName *)&self->params->startEffect;
        Handle out;
        func_00238C80(&out, (s128)self->location, &name, (s128 &)self->direction, self->params->scale);
        name = *(const SetName *)&self->params->startSound;
        func_00238D48((s128)self->location, &name);
        name = *(const SetName *)&self->params->trailEffect;
        func_00238C80(&out, (s128 &)self->location, &name, (s128)self->direction, self->params->scale);
        *(Handle *)self->trail = out;
        SetName sound = *(const SetName *)&self->params->flySound;
        self->sound = func_00238D48((s128 &)self->location, &sound);
    }
    self->hitWall = false;
}
