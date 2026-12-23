/* Ground shadows: find the floor below a point and build or queue a tilted decal on it. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

extern "C" {
u128 func_0044BD80(u128, s32, f32);
}

struct Vec4;

/* A lane reference: the source writes v[i] and reads or stores it as a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    f32 get() const;
    void operator=(f32 value) const;
};

struct Vec4 {
    Vec v;
    Vec4() {}
    Vec4(Vec a) : v(a) {}
    ElemRef operator[](s32 i) { return ElemRef(this, i); }
    u128 &wide() { return *(u128 *)&v; }
    const u128 &wide() const { return *(const u128 *)&v; }
};

static inline f32 low(u128 v)
{
    f32 f;
    /* matching device: extract the low word without converting its float bits. */
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

/* Lane read with the shift amount taken from the lane number. */
static inline f32 lane(u128 v, s32 i)
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    return low(t);
}

inline f32 ElemRef::get() const { return lane((u128)p->v, i); }
inline void ElemRef::operator=(f32 value) const { p->v = (Vec)func_0044BD80(p->wide(), i, value); }

static inline f32 getW(Words v)
{
    return low((u128)__builtin_mips5900_prot3w((Words)__builtin_mips5900_pcpyud((Pair)v, (Pair)(u128)0)));
}
static inline f32 getY(Words v) { return low((u128)__builtin_mips5900_prot3w(v)); }

static inline Words withY(Words v, f32 y)
{
    Pair xy;
    /* matching device: interleave Y with the old X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), xy);
}

/* Pack four float bit patterns, X and Y first. */
static inline s128 wideBits(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

static inline Words bits(f32 x, f32 y, f32 z, f32 w) { return (Words)wideBits(x, y, z, w); }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scaled(Vec v, f32 k) { return __builtin_mips5900_vmulf(15, v, k, v); }
static inline Words raised(Words v, f32 k) { return withY(v, getY(v) + k); }

static inline Vec dot3(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(Vec v) { return __builtin_sqrtf(low((u128)(Words)dot3(v))); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* The same operation with the result kept in the register of the input. */
static inline Vec normalizeSame(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

static inline f32 mix(f32 a, f32 b, f32 t) { return a + (b - a) * t; }

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
    Matrix(Vec a, Vec b, Vec c, Vec d) : x(a), y(b), z(c), w(d) {}
    void operator=(const Matrix &m)
    {
        x.wide() = m.x.wide();
        y.wide() = m.y.wide();
        z.wide() = m.z.wide();
        w.wide() = m.w.wide();
    }
    Matrix(const Matrix &m)
    {
        x.wide() = m.x.wide();
        y.wide() = m.y.wide();
        z.wide() = m.z.wide();
        w.v = m.w.v;
    }
    /* Copies a result with four quadword moves. */
    explicit Matrix(const Matrix *m)
    {
        x.wide() = m->x.wide();
        y.wide() = m->y.wide();
        z.wide() = m->z.wide();
        w.wide() = m->w.wide();
    }
    Vec4 &operator[](s32 i) { return (&x)[i]; }
    void diagonal(Vec s)
    {
        Vec Z = __builtin_mips5900_vsub(11, s, s, s);
        Vec X = __builtin_mips5900_vsub(14, s, s, s);
        s = __builtin_mips5900_vsub(13, s, s, s);
        Vec one = unit;
        x.v = X;
        y.v = s;
        z.v = Z;
        w.v = one;
    }
};

struct Rows;

struct Hit {
    Vec4 position;
    Words normal;
    u8 pad[0xC];
    u8 hit;
};

/* Surfaces found near a point. */
/* matching device: the alignment gives the pair an integer mode, as in the retail frame. */
struct Contacts {
    u8 *items;
    s32 count;
} __attribute__((aligned(8)));

struct Object;
/* One queued decal. */
struct Decal {
    u8 used;
    s32 color;
    f32 alpha;
    Matrix world;
    void put(const Matrix &m)
    {
        world.x.wide() = m.x.wide();
        world.y.wide() = m.y.wide();
        world.z.wide() = m.z.wide();
        world.w.wide() = m.w.wide();
    }
    void set(s32 color_, f32 alpha_, const Matrix &m)
    {
        color = color_;
        alpha = alpha_;
        world.x.wide() = m.x.wide();
        world.y.wide() = m.y.wide();
        world.z.wide() = m.z.wide();
        world.w.wide() = m.w.wide();
    }
};

extern "C" {
extern void *D_0064943C;
extern f32 D_0064AEE0;
Object *func_00221644();
Vec *func_002540CC(void *);
Decal *func_00285E0C();
void func_0029023C(Hit *, u128, Vec, Object *, s32, s32);
Matrix *func_00359EF8(Matrix *, u128, Words, Words);
Matrix *func_00359F44(Matrix *, const Matrix *);
void func_00441F40(Rows *);
Matrix *func_00441F70(Matrix *, const void *, const Matrix *);
f32 func_004748AC(Vec, Vec);
void func_0029045C(Contacts *, u128, s32, s32, s32, f32);
void func_002861D8(Words position, f32 size, f32 depth, Object *owner, s32 color);
void func_00286558(Words from, Words to, f32 nearAlpha, f32 farAlpha, Object *owner, s32 color);
s32 func_00286EEC(Words position, Matrix *out, f32 *alpha, f32 depth);
s32 func_0028711C(Words from, Words to, Matrix *out, f32 depth, f32 width);
}

/* matching device: the same call with the end point passed as an integer quadword. */
namespace quadword {
extern "C" void func_0029023C(Hit *, u128, Words, Object *, s32, s32);
}

/* A translation: packed words for the basis, VU lanes for the position. */
struct Rows {
    Words x, y, z;
    Vec w;
    Rows() { func_00441F40(this); }
    Rows(const Rows &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline Rows translation(u128 t)
{
    Rows m;
    /* The two masked moves write all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)t, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    Pair zero = (Pair)(u128)0;
    Pair r3 = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)unit));
    Pair r1 = __builtin_mips5900_pcpyud(r3, zero);
    Words r0 = __builtin_mips5900_prot3w((Words)r1);
    Words r2 = __builtin_mips5900_prot3w(r0);
    m.w = w;
    m.x = r0;
    m.y = (Words)r1;
    m.z = r2;
    return Rows(m);
}

static inline u128 flat(Vec v)
{
    s128 row = (s128)v;
    s128 zw = m2c_ee_prot3w(m2c_ee_ppacw_bits(0.0f, row));
    return (u128)m2c_ee_pcpyld(zw, row);
}

static inline Matrix scaling(u128 s)
{
    Matrix m;
    m.diagonal((Vec)s);
    return Matrix(m.x.v, m.y.v, m.z.v, m.w.v);
}

static inline Matrix lookAt(Words eye, Words target, Words up)
{
    Matrix m;
    return Matrix(func_00359EF8(&m, (u128)eye, target, up));
}

static inline Matrix inverse(const Matrix &a)
{
    Matrix m;
    return Matrix(func_00359F44(&m, &a));
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix operator*(const Rows &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline bool tooFar(Words position)
{
    Vec d = sub(*func_002540CC(D_0064943C), (Vec)position);
    return func_004748AC(d, d) > D_0064AEE0 * D_0064AEE0;
}

s32 func_00286EEC(Words position, Matrix *out, f32 *alpha, f32 depth)
{
    Words start = raised(position, 0.5f);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    Hit hit;
    func_0029023C(&hit, (u128)start, add((Vec)start, down), 0, 0, 0);
    if (!hit.hit)
        return 0;

    Matrix basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    Rows moved = translation(hit.position.wide());
    *out = moved * basis;
    Vec4 point;
    point.wide() = hit.position.wide();
    *alpha = 1.0f - point[3].get();
    return 1;
}

void func_00286558(Words from, Words to, f32 nearAlpha, f32 farAlpha, Object *owner, s32 color)
{
    if (func_00221644() != owner && tooFar(from))
        return;

    Words start = raised(from, 0.5f);
    Hit hit;
    quadword::func_0029023C(&hit, (u128)start, to, owner, 0, 0);
    if (!hit.hit)
        return;
    Decal *decal = func_00285E0C();
    if (!decal)
        return;

    Vec4 point;
    point.wide() = hit.position.wide();
    f32 weight = point[3].get();
    f32 radius = mix(getW(start), getW(to), weight);
    Matrix scale = scaling((u128)wideBits(radius, 1.0f, radius, 0.0f));
    Matrix basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    f32 alpha = mix(nearAlpha, farAlpha, weight);
    Rows moved = translation(hit.position.wide());
    decal->set(color, alpha, moved * basis * scale);
}

void func_002861D8(Words position, f32 size, f32 depth, Object *owner, s32 color)
{
    if (func_00221644() != owner && tooFar(position))
        return;

    position = raised(position, 0.5f);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    Hit hit;
    func_0029023C(&hit, (u128)position, add((Vec)position, down), owner, 0, 0);
    if (!hit.hit)
        return;
    Decal *decal = func_00285E0C();
    if (!decal)
        return;

    Matrix scale = scaling((u128)wideBits(size, 1.0f, size, 0.0f));
    Matrix basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    u128 side = flat(normalize(cross(up, forward)));
    basis[0].wide() = side;
    u128 top = flat(normalize(up));
    basis[1].wide() = top;
    basis[2].wide() = flat(normalizeSame(cross((Vec)side, (Vec)top)));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, 1.0f);
    Rows moved = translation(hit.position.wide());
    decal->put(moved * basis * scale);
    decal->color = color;
    /* matching device: name the result early so that its slot comes before the copied point. */
    Contacts contacts;
    Contacts *found = &contacts;
    Vec4 point;
    point.wide() = hit.position.wide();
    decal->alpha = 1.0f - point[3].get();
    func_0029045C(found, hit.position.wide(), 0, 0, 0, 1.0f);
    if (contacts.items)
        delete[] contacts.items;
}

s32 func_0028711C(Words from, Words to, Matrix *out, f32 depth, f32 width)
{
    f32 half = 0.5f;
    from = raised(from, half);
    to = raised(to, half);
    Vec offset = scaled(sub((Vec)from, (Vec)to), half);
    f32 one = 1.0f;
    f32 size = length(offset);
    Words mid = (Words)scaled(add((Vec)from, (Vec)to), half);
    Vec down = (Vec)bits(0.0f, -depth, 0.0f, 0.0f);
    Hit hit;
    func_0029023C(&hit, (u128)from, add((Vec)from, down), 0, 0, 0);
    if (!hit.hit)
        return 0;

    Matrix basis;
    Vec up = (Vec)hit.normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, one, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].v = side;
    up = normalize(up);
    basis[1].v = up;
    basis[2].v = normalizeSame(cross(side, up));
    basis[3].wide() = (u128)wideBits(0.0f, 0.0f, 0.0f, one);
    Matrix world = inverse(lookAt(mid, from, bits(0.0f, one, 0.0f, 0.0f)));
    Words center = withY(mid, getY((Words)hit.position.wide()));
    world.w.wide() = (u128)center;
    world[3][3] = one;
    Matrix scale = scaling((u128)wideBits(width, one, size, 0.0f));
    Matrix placed(&world);
    *out = placed * basis * scale;
    return 1;
}
