/* Turns the listed joints of a skeleton towards the camera: mode 1 faces it fully, the other modes only turn around Y.
   The joint keeps its scale. Layout inferred from the accesses. */
#include "common.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the unit W lane. */
register Vec unit asm("vf0");

struct Name { u128 lo, hi; };
struct Row { s128 q; };
struct Matrix {
    Row row[4];
    Matrix();
};

extern "C" {
/* matching device: the matched definition returns this pointer as a word. */
Matrix *func_0023CE90(void *);
s32 func_0023C168(void *, const Name *);
Matrix *func_00441F70(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    func_00441F70(&m, &a, &b);
    return m;
}

static inline Vec asVec(s128 q) { return (Vec)q; }
static inline m2c_ee_v4si asWords(s128 q) { return (m2c_ee_v4si)q; }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }

static inline s128 scaled(s128 q, f32 k)
{
    return (s128)__builtin_mips5900_vmulf(15, asVec(q), k, asVec(q));
}

static inline Vec LengthSquared(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return d;
}

/* The squared length and the result share one variable. */
static inline Vec NormalizeD(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inv, d);
    return d;
}

static inline Vec NormalizeV(Vec v)
{
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, LengthSquared(v), 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return v;
}

static inline s128 SetY(Vec v, f32 y)
{
    s128 lo;
    /* matching device: replace Y while preserving the other three lanes. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud((s128)v, (s128)v), lo);
}

struct Skeleton { u8 pad[0x80]; Matrix world; };
/* The pointer difference and multiplication by 0x30 give the record stride. */
struct Entry {
    Name name;
    s32 mode, joint;
    u8 pad28[8];
};
struct List {
    Entry *begin, *end;
    u32 size() const { return end - begin; }
};
struct State { u8 pad[0x50]; List *list; };

extern "C" {
/* matching device: the matched definitions of the first two pass these pointers as words and the last one takes no
   argument. */
void *func_003B7738(void *);
const Matrix *func_003BAF78(void *);
void func_0023CF78(void *);
}

static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 Low(s128 v)
{
    f32 f;
    /* matching device: read X without converting the bits. */
    asm("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Length(Vec v)
{
    Vec sum = LengthSquared(v);
    return __builtin_sqrtf(Low((s128)sum));
}

static inline s128 SetW(s128 v, f32 w)
{
    /* matching device: insert W while preserving XYZ. */
    s128 hi = m2c_ee_ppacw_bits(w, v);
    return m2c_ee_pcpyld(m2c_ee_prot3w(hi), v);
}

/* Transposes the rotation; the last row takes the W lanes and (0, 0, 0, 1). */
static inline void TransposeRotation(Matrix &m)
{
    m2c_ee_v4si x = asWords(m.row[0].q), y = asWords(m.row[1].q);
    m2c_ee_v4si w = (m2c_ee_v4si)SetW(0, 1.0f);
    m2c_ee_v4si z = asWords(m.row[2].q);
    s128 a = (s128)__builtin_mips5900_pextlw(y, x);
    s128 b = (s128)__builtin_mips5900_pextuw(y, x);
    s128 c = (s128)__builtin_mips5900_pextlw(w, z);
    s128 d = (s128)__builtin_mips5900_pextuw(w, z);
    m.row[0].q = m2c_ee_pcpyld(c, a);
    m.row[1].q = m2c_ee_pcpyud(a, c);
    m.row[2].q = m2c_ee_pcpyld(d, b);
    m.row[3].q = m2c_ee_pcpyud(b, d);
}

static inline Matrix Identity()
{
    Matrix m;
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)unit));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.row[1].q = y;
    m.row[0].q = x;
    m.row[2].q = z;
    m.row[3].q = w;
    return Matrix(m);
}

extern "C" void func_0026A034(State *self, Skeleton *skel, void *arg)
{
    if (!self->list || self->list->size() == 0)
        return;

    s128 target = (s128)func_003BAF78(func_003B7738(arg))->row[3].q;
    for (u32 i = 0;; i++) {
        if (i >= self->list->size()) {
            func_0023CF78(skel);
            return;
        }
        Entry *e = &self->list->begin[i];
        if (!e->mode)
            continue;
        if (e->joint < 0) {
            e->joint = func_0023C168(skel, &e->name);
            if (e->joint < 0)
                continue;
        }

        Matrix world = skel->world;
        Matrix *joint = func_0023CE90(skel) + e->joint;
        Matrix transformed = world * *joint;
        s128 lengths = m2c_ee_vec4_bits(Length((Vec)joint->row[0].q), Length((Vec)joint->row[1].q),
                                        Length((Vec)joint->row[2].q), 0.0f);
        s128 right, up, forward;
        if (e->mode == 1) {
            Vec f = NormalizeD(sub((Vec)target, (Vec)transformed.row[3].q));
            forward = (s128)f;
            Vec r = NormalizeD(Cross((Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f), f));
            right = (s128)r;
            Vec u = NormalizeV(Cross(f, r));
            up = (s128)u;
        } else {
            Vec f = NormalizeD((Vec)SetY(sub((Vec)target, (Vec)transformed.row[3].q), 0.0f));
            forward = (s128)f;
            s128 axis = m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f);
            Vec r = NormalizeV(Cross((Vec)axis, f));
            right = (s128)r;
            up = axis;
        }
        Matrix inverse = world;
        TransposeRotation(inverse);
        Matrix facing = Identity();
        facing.row[0].q = SetW(right, 0.0f);
        facing.row[1].q = SetW(up, 0.0f);
        facing.row[2].q = SetW(forward, 0.0f);
        facing = inverse * facing;
        joint->row[0].q = scaled(facing.row[0].q, Low(lengths));
        joint->row[1].q = scaled(facing.row[1].q, Low(m2c_ee_prot3w(lengths)));
        joint->row[2].q = scaled(facing.row[2].q, Low(m2c_ee_pcpyud(lengths, 0)));
    }
}
