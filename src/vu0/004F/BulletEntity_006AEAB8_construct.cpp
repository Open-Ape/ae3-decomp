/* Constructor of a flying effect object: reads the named parameters, sets up its direction and speed, creates the
   optional model and starts the first and the trail effects. */
#include "game/entity/BulletEntity_006AEAB8.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));

/* matching device: use the fixed VU basis vector. */
register Vec unit asm("vf0");

static inline s32 equal(u128 a, u128 b)
{
    Words eq = __builtin_mips5900_pceqw((Words)a, (Words)b);
    s32 result;
    /* matching device: reduce the packed comparison to one flag. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(eq));
    return result;
}

/* A 32-character name; it is cleared and compared as two quadwords. */
struct Name {
    char bytes[32];
    Name()
    {
        Words zero = (Words)(__int128_t)0;
        ((Words *)this)[0] = zero;
        ((Words *)this)[1] = zero;
    }
    Name(const char *text);
    bool operator==(const Name &o) const { return equal(((u128 *)this)[0], ((u128 *)&o)[0]) && equal(((u128 *)this)[1], ((u128 *)&o)[1]); }
    bool operator!=(const Name &o) const { return !(*this == o); }
} __attribute__((aligned(16)));

struct Handle { s16 index, id; } __attribute__((packed, aligned(2)));

struct Matrix {
    u128 row[4];
    Matrix();
    Matrix(Matrix &m, u128 r0, u128 r1, u128 r2, u128 r3) 
    {
        row[2] = r2;
        m.row[0] = r0;
        m.row[1] = r1;
        row[0] = r0;
        row[1] = r1;
        /* matching device: emits nothing; keeps the store of m.row[2] last. */
        asm("" : "+r"(r2) : "r"(r3));
        m.row[3] = r3;
        row[3] = r3;
        m.row[2] = r2;
    }
    Matrix(const Matrix &m, u128 z, u128 w)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = z;
        row[3] = w;
    }
};

struct TranslationRows {
    Words x;
    Pair y;
    Words z;
    Vec w;
    TranslationRows() {}
    TranslationRows(const TranslationRows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

struct PlacedRows {
    u128 x, y, z, w;
    PlacedRows(const TranslationRows &m)
    {
        (Words &)x = m.x;
        (Pair &)y = m.y;
        (Words &)z = m.z;
        (Vec &)w = m.w;
    }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

struct Model { u8 pad00[0xFC]; void *motion; };

/* matching device: compare through the vector type, field by field. */
static inline bool modelIs(const BulletParams *p, const Name &o)
{
    return equal((u128)((const Words *)&p->model)[0], (u128)((const Words *)&o)[0]) && equal((u128)((const Words *)&p->model)[1], (u128)((const Words *)&o)[1]);
}

static inline bool motionIs(const BulletParams *p, const Name &o)
{
    return equal((u128)((const Words *)&p->motion)[0], (u128)((const Words *)&o)[0]) && equal((u128)((const Words *)&p->motion)[1], (u128)((const Words *)&o)[1]);
}

extern "C" {
extern s64 D_006A2F28;
extern u8 BulletEntity_006AEAB8_vtable[];
extern const char D_006E9C38[], D_006E9C40[], D_006E9C50[];
extern f32 D_00635488;
/* matching device: names, matrices and vectors are declared with the layouts of this file. Some definitions use other
   type names, a plain address or a word for the same argument. */
void Entity_construct_base(BulletEntity_006AEAB8 *, const char *, s32, void *, s32);
s32 func_001D4374();
void *func_00246F88(const char *, s32);
void Octaword_fromText(Name *, const char *);
BulletParams *func_001D4330(void *, const Name &);
Handle *func_00238C80(Handle *, u128, Name, u128, f32);
s32 func_00238D48(u128, Name);
Matrix func_00238DF8(u128);
void func_00441F40(void *);
/* Returns its first argument, as in its definition. That matters here: a void prototype changes the store order. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
u128 func_0044BD3C(f32, f32, f32, f32);
u128 func_0044C3C8(u128, f32);
Matrix *func_004585E0(Matrix *, u128);
f32 fastSin(f32);
f32 fastCos(f32);
void *func_00281870();
void *func_0028197C(void *, const Name &);
Model *func_0027F8CC(void *, const Name &, const Matrix &, s32);
void func_0023C3D8(void *, const Name &);
s32 func_001651E4(Handle *);
void *func_001652A8(Handle *);
void func_0015DF6C(void *, const Matrix *);
void func_0015E104(Matrix *, u128, u128);
}

inline Name::Name(const char *text) { Octaword_fromText(this, text); }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    /* matching device: pack each pair of scalar lanes separately. */
    Words xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

static inline Vec sumLanes(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Vec normalize(Vec v)
{
    Vec d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline f32 dot(Vec a, Vec b)
{
    Vec v = sumLanes(__builtin_mips5900_vmul(15, a, b, a));
    f32 x;
    /* matching device: read lane X through its low word. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* Shortest rotation that turns the Z axis into the given unit vector. */
static inline u128 fromZ(Vec to)
{
    Vec axis = (Vec)MakeVec4(0.0f, 0.0f, 1.0f, 0.0f);
    f32 s = dot(axis, to) + 1.0f;
    f32 length = __builtin_sqrtf(s + s);
    Vec cross = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(axis, to), to, axis);
    cross = __builtin_mips5900_vmulf(15, cross, 1.0f / length, cross);
    return func_0044C3C8((u128)cross, length * 0.5f);
}

static inline u128 negate(u128 v)
{
    Vec zero = __builtin_mips5900_vsub(15, unit, unit, unit);
    return (u128)__builtin_mips5900_vsub(15, zero, (Vec)v, zero);
}

static inline PlacedRows Translate(u128 t)
{
    TranslationRows m;
    func_00441F40(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = r1;
    m.z = r2;
    return PlacedRows(m);
}

static inline Matrix RotateY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 r0 = func_0044BD3C(c, 0.0f, -s, 0.0f);
    u128 r1 = func_0044BD3C(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = func_0044BD3C(s, 0.0f, c, 0.0f);
    u128 r3 = func_0044BD3C(0.0f, 0.0f, 0.0f, 1.0f);
    return Matrix(m, r0, r1, r2, r3);
}

static inline Matrix Scale(f32 s)
{
    Matrix m;
    return Matrix(*func_004585E0(&m, func_0044BD3C(s, s, s, 0.0f)));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    func_00441F70(&r, &a, &b);
    return r;
}

static inline void *findModelSet()
{
    return func_0028197C(func_00281870(), Name(D_006E9C50));
}

/* matching device: (u128 &) reads or writes a vector as a quadword, which keeps the order of the loads and stores. */
extern "C" void BulletEntity_006AEAB8_construct(BulletEntity_006AEAB8 *self, void *owner, const char *key,
                                                u128 position, u128 direction, void *source)
{
    Entity_construct_base(self, D_006E9C38, 0x110, owner, 7);
    *(void **)self = BulletEntity_006AEAB8_vtable;
    self->link.shot = 0;
    self->link.params = 0;
    self->link.event = 0;
    self->link.target = 0;
    self->link.listener = 0;
    s64 id = D_006A2F28++;
    self->source = (Entity *)source;
    ((Handle *)self->trail)->index = -1;
    ((Handle *)self->trail)->id = -1;
    self->serial = id;

    void *table = func_00246F88(D_006E9C40, func_001D4374());
    BulletParams *p = func_001D4330(table, Name(key));
    self->params = p;
    self->ownParams = 0;
    (u128 &)self->previous = (u128 &)self->location = (u128)position;
    Vec dir = normalize((Vec)direction);
    (u128 &)self->velocity = (u128)__builtin_mips5900_vmulf(15, dir, p->speed, dir);
    (u128 &)self->direction = (u128)dir;
    self->angle = 0.0f;
    self->timeLeft = p->lifetime;
    self->motionTime = 0.0f;
    self->orientation = (simd::Vector)fromZ(dir);
    self->position = (simd::Vector)position;
    if (modelIs(self->params, Name())) {
        self->model = 0;
    } else {
        self->model = func_0027F8CC(findModelSet(), (const Name &)self->params->model,
                                    Translate((u128)self->location) * func_00238DF8((u128)self->direction)
                                        * RotateY(self->angle)
                                        * Scale(self->params->scale), 0);
        const Name &motion = (const Name &)self->params->motion;
        if (!motionIs(self->params, Name()))
            func_0023C3D8(((Model *)self->model)->motion, motion);
    }
    Handle out;
    func_00238C80(&out, (u128 &)self->location, (const Name &)self->params->startEffect, (u128 &)self->direction, 1.0f);
    func_00238D48((u128)self->location, (const Name &)self->params->startSound);
    func_00238C80(&out, (u128)self->location, (const Name &)self->params->trailEffect, (u128 &)self->direction,
                  self->params->scale);
    *(Handle *)self->trail = out;
    if (func_001651E4((Handle *)self->trail)) {
        Matrix place;
        func_0015E104(&place, negate((u128)self->direction), (u128)self->location);
        func_0015DF6C(func_001652A8((Handle *)self->trail), &place);
    }
    self->active = true;
    self->hitWall = false;
    self->hitTest = 0;
    f32 radius = self->params->hitRadius;
    if (!(self->params->speed * D_00635488 < radius))
        self->hitTest = radius == 0.0f ? 1 : 2;
    self->f101 = false;
}
