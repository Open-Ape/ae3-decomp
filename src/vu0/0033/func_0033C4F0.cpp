/* Turns up to three named joints toward a target: builds an aiming matrix for each joint, blends it with the current
   pose and makes the result orthogonal again. Names are inferred. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

typedef int Words __attribute__((vector_size(16)));
typedef long long Pair __attribute__((vector_size(16)));
struct Matrix { u128 row[4]; Matrix(); };

extern "C" {
/* matching device: names, matrices and vectors are declared with the layouts of this file. Some definitions use other
   type names, a plain address or a word for the same argument. */
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
s32 func_0033A4D0(void **, const char *);
Matrix *func_0033A534(void **);
Matrix *func_0033A660(void **);
Matrix *func_0033A430(void **);
s32 func_0033A508(void **, s32);
Matrix func_0033A798(void **, s32);
Matrix func_0033A8E0(void **);
f32 func_0036DBF4(f32);
void func_0023CF80(void *);
}

static inline Vec Dot(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline Vec Normalize(Vec v)
{
    Vec d = Dot(v, v);
    f32 q = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, q, d);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 GetX(Vec v)
{
    f32 x;
    /* matching device: read the low word without a numeric conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline s128 SetW(s128 v, f32 w)
{
    s128 zw;
    /* matching device: pack W alongside the original Z. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_prot3w(zw), v);
}

static inline Vec Add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec Sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec Transform(const Matrix &m, Vec v)
{
    Vec r = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vec)m.row[3], v, 8, r);
}

static inline Matrix Translate(s128 offset)
{
    Matrix m;
    /* The two masked writes together define all four lanes. */
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)offset, w);
    w = __builtin_mips5900_vmove(8, unit, w);
    s128 y = m2c_ee_pcpyud(m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit)), 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[3] = (u128)w;
    m.row[1] = y;
    m.row[0] = x;
    m.row[2] = z;
    return Matrix(m);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Matrix operator*(const Matrix &a, Vec s)
{
    Matrix m;
    m.row[0] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[0], s, 1, s);
    m.row[1] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[1], s, 1, s);
    m.row[2] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[2], s, 1, s);
    m.row[3] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[3], s, 1, s);
    return m;
}

/* Scales a matrix by lane X of s. */
static inline Matrix ScaledHold(const Matrix &a, Vec s)
{
    Matrix m;
    /* matching device: reserve $15 until the last row is stored, so that the blend moves use $14. Emits nothing. */
    register s32 busy asm("$15");
    asm("" : "=r"(busy));
    m.row[0] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[0], s, 1, s);
    m.row[1] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[1], s, 1, s);
    m.row[2] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[2], s, 1, s);
    m.row[3] = (u128)__builtin_mips5900_vmulbc(15, (Vec)a.row[3], s, 1, s);
    asm("" : "=m"(m.row[3]) : "m"(m.row[3]), "r"(busy));
    return m;
}

/* Adds two matrices and keeps a second copy of the result. */
static inline Matrix Sum(const Matrix &a, const Matrix &b, Matrix &copy)
{
    Matrix m;
    /* matching device: the four rows are added in fixed VU registers, in the order 2, 1, 0, 3. */
    register Vec s2 asm("vf4") = (Vec)a.row[2];
    s2 = __builtin_mips5900_vadd(15, s2, (Vec)b.row[2], s2);
    (Vec &)copy.row[2] = s2;
    (Vec &)m.row[2] = s2;
    register Vec s1 asm("vf5") = (Vec)a.row[1];
    s1 = __builtin_mips5900_vadd(15, s1, (Vec)b.row[1], s1);
    (Vec &)copy.row[1] = s1;
    (Vec &)m.row[1] = s1;
    register Vec s0 asm("vf2") = (Vec)a.row[0];
    s0 = __builtin_mips5900_vadd(15, s0, (Vec)b.row[0], s0);
    (Vec &)m.row[0] = s0;
    (Vec &)copy.row[0] = s0;
    register Vec s3 asm("vf3") = (Vec)a.row[3];
    s3 = __builtin_mips5900_vadd(15, s3, (Vec)b.row[3], s3);
    (Vec &)m.row[3] = s3;
    (Vec &)copy.row[3] = s3;
    return m;
}

/* Inferred from the three named joints and their blend factors. */
struct Joint {
    const char *name;
    f32 weight, scale, adjustment, height;
};
struct Aim {
    u8 pad[4];
    void **owner;
    u8 pad08[12];
    u8 active;
    Vec target;
    Joint joints[3];
};

static inline u8 Within(Vec a, Vec b, f32 angle)
{
    f32 alignment = GetX(Dot(a, b));
    return alignment > func_0036DBF4(angle);
}

/* matching device: the empty asm statements emit nothing. They keep a value live or order two values; fixed
   registers hold the row sums, the normalised rows and the blend product. */
extern "C" void func_0033C4F0(Aim *self)
{
    if (!self->active)
        return;

    self->active = 0;
    s32 changed = 0;
    Vec v;
    for (s32 i = 0; i < 3; ++i) {
        Aim *entry = (Aim *)((u32)self + i * sizeof(Joint));
        if (!entry->joints[0].name || entry->joints[0].weight == 0.0f)
            continue;

        s128 none = 0;
        s128 high = m2c_ee_pcpyud(none, none);
        s32 index = func_0033A4D0(self->owner, entry->joints[0].name);
        Matrix *poses = func_0033A534(self->owner);
        Matrix *locals = func_0033A660(self->owner);
        s32 at = index << 6;
        void **owner = self->owner;
        /* matching device: a vector-typed zero keeps its own register; the height goes in above the low word. */
        Words lo = (Words)(__int128_t)0;
        asm("pextlw %0,%1,%0" : "+r"(lo) : "r"(entry->joints[0].height));
        Matrix *pose = (Matrix *)((u8 *)poses + at);
        Matrix *local = (Matrix *)((u8 *)locals + at);
        s128 up = m2c_ee_pcpyld(high, (s128)lo);
        Matrix *world = func_0033A430(owner);
        s128 pos = (s128)local->row[3];
        Vec point = Transform(*world, Add((Vec)pos, (Vec)up));
        Vec target = self->target;
        target = Sub(target, point);
        /* matching device: the squared length is held in vf4. */
        register Vec reach asm("vf4") = Dot(target, target);
        v = __builtin_mips5900_vmulf(15, target, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, reach, 1)), reach);
        s128 dir = (s128)v;

        *local = Translate(pos);
        Matrix parent = func_0033A798(self->owner, func_0033A508(self->owner, index));
        parent.row[3] = (u128)unit;
        Matrix root = func_0033A8E0(self->owner);
        root.row[3] = (u128)unit;
        Vec facing = Normalize(Transform(parent * root, (Vec)dir));
        s128 forward = SetW((s128)facing, 0.0f);

        Matrix aim;
        if (Within((Vec)pose->row[2], (Vec)forward, 1.047197342f))
            entry->joints[0].adjustment = -0.4f;

        aim.row[2] = (u128)forward;
        {
            /* matching device: the side vector is held in vf1 while it is normalised. */
            register Vec side asm("vf1") = Cross((Vec)pose->row[1], (Vec)forward);
            Vec d;
            d = __builtin_mips5900_vmul(15, side, side, side);
            d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
            d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
            d = __builtin_mips5900_vmulf(15, side, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
            aim.row[0] = (u128)d;
            v = d;
        }
        v = Normalize(Cross((Vec)forward, v));
        aim.row[1] = (u128)v;
        aim.row[3] = pose->row[3];

        f32 weight = entry->joints[0].weight;
        f32 factor = entry->joints[0].scale;
        /* matching device: the blend factor is held in $f2, and its two inputs stay live until it is formed. Emits nothing. */
        register f32 k asm("$f2") = weight * factor;
        asm("" : "+f"(k) : "f"(weight), "f"(factor));
        Vec blend;
        blend = __builtin_mips5900_vpromotef(k);
        Matrix original = *pose;
        Matrix sum = Sum(ScaledHold(aim, blend),
                         original * (blend = __builtin_mips5900_vpromotef(({ f32 rest = __builtin_mips5900_vgetf(blend, 1); rest = 1.0f - rest; rest; }))), aim);
        /* matching device: the three rows are normalised in fixed VU registers. The empty asm statements below only keep the
         * source rows live and emit nothing. */
        register Vec z asm("vf6");
        register Vec y asm("vf1");
        register Vec x asm("vf3");
        Vec s1 = (Vec)aim.row[1];
        Vec s2 = (Vec)aim.row[2];
        z = __builtin_mips5900_vmul(15, s2, s2, s2);
        z = __builtin_mips5900_vaddbc(11, z, z, 2, z);
        z = __builtin_mips5900_vaddbc(15, z, z, 4, z);
        z = __builtin_mips5900_vmulf(15, s2, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, z, 1)), z);
        asm("" : "+j"(z) : "j"(s2));
        asm("" : "+j"(z) : "j"(y));
        aim.row[2] = (u128)z;
        y = __builtin_mips5900_vmul(15, s1, s1, s1);
        y = __builtin_mips5900_vaddbc(11, y, y, 2, y);
        y = __builtin_mips5900_vaddbc(15, y, y, 4, y);
        y = __builtin_mips5900_vmulf(15, s1, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, y, 1)), y);
        asm("" : "+j"(y) : "j"(s1));
        Vec s0 = Cross(y, z);
        x = __builtin_mips5900_vmul(15, s0, s0, s0);
        aim.row[1] = (u128)y;
        x = __builtin_mips5900_vaddbc(11, x, x, 2, x);
        x = __builtin_mips5900_vaddbc(15, x, x, 4, x);
        x = __builtin_mips5900_vmulf(15, s0, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, x, 1)), x);
        asm("" : "+j"(x) : "j"(s0));
        aim.row[0] = (u128)x;
        {
            /* matching device: the second row is formed again in vf2. */
            register Vec w asm("vf2") = Cross(z, x);
            w = Normalize(w);
            (Vec &)aim.row[1] = w;
        }
        aim.row[3] = pose->row[3];
        *pose = aim;
        changed = 1;
    }
    if (changed)
        func_0023CF80(*(void **)self->owner[1]);
}
