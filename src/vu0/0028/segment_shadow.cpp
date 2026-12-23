/* Drop a blob shadow under a segment: find the floor below it and queue a stretched, tilted decal. */
/* matching device: -mvu0-use-vf1-vf31 enables the vector arithmetic. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant W lane. */
register Vec unit asm("vf0");

extern "C" {
f32 func_0044BD5C(Vec, s32);
u128 func_0044BD80(u128, s32, f32);
}

struct Vec4;

/* A lane reference: the source writes v[i] and reads or stores it as a float. */
struct ElemRef {
    Vec4 *const p;
    const s32 i;
    ElemRef(Vec4 *p_, s32 i_) : p(p_), i(i_) {}
    operator f32() const;
    f32 get() const;
    void operator=(f32 value) const;
    void operator=(const ElemRef &o) const;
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

/* Lane read and write with the shift amount taken from the lane number. */
static inline f32 lane(u128 v, s32 i)
{
    u128 t;
    /* matching device: extract the selected lane with mtsab and qfsrv. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(i * 4), "r"(v));
    return low(t);
}

static inline u128 withLane(u128 v, s32 i, f32 value)
{
    u128 mask = 0xFFFFFFFF;
    Pair word;
    /* matching device: take just the low word of the float. */
    __asm__("pand %0,%1,%2" : "=r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate the word and mask into the same lane. */
    __asm__("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1"
            : "+r"(word), "+r"(mask) : "r"(16 - i * 4));
    Pair keep = __builtin_mips5900_pnor((Pair)mask, (Pair)(u128)0);
    return (u128)__builtin_mips5900_por(__builtin_mips5900_pand((Pair)v, keep), word);
}

inline ElemRef::operator f32() const { return func_0044BD5C(p->v, i); }
inline f32 ElemRef::get() const { return lane((u128)p->v, i); }
inline void ElemRef::operator=(f32 value) const { p->v = (Vec)func_0044BD80(p->wide(), i, value); }
inline void ElemRef::operator=(const ElemRef &o) const { *this = (f32)o; }

static inline f32 getY(Words v) { return low((u128)__builtin_mips5900_prot3w(v)); }

static inline Words withY(Words v, f32 y)
{
    Pair xy;
    /* matching device: interleave Y with the old X lane. */
    __asm__("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return (Words)__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((Pair)v, (Pair)v), xy);
}

static inline Words bits(f32 x, f32 y, f32 z, f32 w) { return (Words)m2c_ee_vec4_bits(x, y, z, w); }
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

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

struct Matrix {
    Vec4 x, y, z, w;
    Matrix() throw();
    Matrix(Vec a, Vec b, Vec c, Vec d) : x(a), y(b), z(c), w(d) {}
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
        Vec one = unit; x.v = X; y.v = s; z.v = Z; w.v = one;
    }
};

struct Hit {
    Vec4 position;
    Words normal;
    u8 pad[0xC];
    u8 hit;
};

struct Object;
/* One queued decal. */
struct Decal {
    u8 used;
    s32 color;
    f32 alpha;
    Matrix world;
    void set(s32 color_, f32 alpha_, const Matrix &m)
    {
        color = color_;
        alpha = alpha_;
        /* matching device: finish the scalar fields before the matrix. */
        asm("" : : : "memory");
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
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
f32 func_004748AC(Vec, Vec);
void func_00286898(Words from, Words to, f32 depth, f32 width, f32 nearAlpha, f32 farAlpha, Object *owner, s32 color);
}

static inline Matrix scaling(u128 s)
{
    Matrix m;
    m.diagonal((Vec)s);
    return Matrix(m.x.v, m.y.v, m.z.v, m.w.v);
}

static inline Matrix lookAt(u128 eye, Words target, Words up)
{
    Matrix m;
    return Matrix(func_00359EF8(&m, eye, target, up));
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

static inline bool tooFar(Words position)
{
    Vec d = sub(*func_002540CC(D_0064943C), (Vec)position);
    return func_004748AC(d, d) > D_0064AEE0 * D_0064AEE0;
}

void func_00286898(Words from, Words to, f32 depth, f32 width, f32 nearAlpha, f32 farAlpha, Object *owner, s32 color)
{
    if (func_00221644() != owner && tooFar(from))
        return;

    f32 half = 0.5f;
    Words start = raised(from, half);
    Words high = raised(to, half);
    /* matching device: hold the second end as an integer quadword. */
    u128 end = (u128)high;
    Vec mid = scaled(add((Vec)start, (Vec)end), half);
    Vec4 middle;
    middle.wide() = (u128)mid;
    f32 size = length(sub(mid, (Vec)end));
    Vec down = (Vec)m2c_ee_vec4_bits(0.0f, -depth, 0.0f, 0.0f);

    Vec4 floor;
    Words normal;
    f32 weight;
    Hit center, first, second;
    func_0029023C(&center, (u128)mid, add(mid, down), owner, 0, 0);
    if (!center.hit) {
        func_0029023C(&first, (u128)start, add((Vec)start, down), owner, 0, 0);
        if (!first.hit) {
            func_0029023C(&second, (u128)end, add((Vec)end, down), owner, 0, 0);
            if (!second.hit)
                return;
            floor = second.position;
            Vec4 point = second.position;
            weight = point[3].get();
        } else {
            floor = first.position;
            Vec4 point = first.position;
            weight = point[3].get();
        }
        ElemRef x = floor[0];
        f32 value = middle[0];
        x.p->v = (Vec)withLane((u128)x.p->v, x.i, value);
        floor[2] = middle[2];
        normal = bits(0.0f, 1.0f, 0.0f, 0.0f);
    } else {
        floor = center.position;
        Vec4 point = center.position;
        weight = point[3].get();
        normal = center.normal;
    }

    Decal *decal = func_00285E0C();
    if (!decal)
        return;
    Matrix scale = scaling((u128)m2c_ee_vec4_bits(width, 1.0f, size, 0.0f));
    Vec zero = (Vec)bits(0.0f, 0.0f, 0.0f, 0.0f);
    Matrix basis;
    Vec up = (Vec)normal;
    Vec forward = (Vec)bits(0.0f, 0.0f, 1.0f, 0.0f);
    Vec side = normalize(cross(up, forward));
    basis[0].wide() = (u128)(Words)side;
    up = normalize(up);
    basis[1].wide() = (u128)(Words)up;
    basis[2].wide() = (u128)(Words)normalize(cross(side, up));
    basis[3].v = (Vec)m2c_ee_vec4_bits(0.0f, 0.0f, 0.0f, 1.0f);
    basis[0][3] = 0.0f;
    basis[1][3] = 0.0f;
    basis[2][3] = 0.0f;
    /* matching device: keep the weight in a float register. */
    asm("" : "+f"(weight));
    f32 alpha = nearAlpha + (farAlpha - nearAlpha) * weight;
    Matrix world = inverse(lookAt((u128)middle.v, (Words)start, bits(0.0f, 1.0f, 0.0f, 0.0f)));
    world.w.wide() = floor.wide();
    world[3][3] = 1.0f;
    Matrix placed = world;
    decal->set(color, alpha, placed * basis * scale);
}
