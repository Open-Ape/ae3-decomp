/*
 * Turns the nodes of the list so that they face the camera: their z axis points to it. Mode 1 (BILLBOARD_FULL) faces it
 * fully, mode 2 (BILLBOARD_UPRIGHT) only turns around the y axis. The nodes keep their size. The matrices of the animator
 * are changed, so this has to be done again for each camera.
 *
 * The function is in a file of its own because it does not match in remora_object.cpp yet. The classes: include/game/models/remora_object.h.
 */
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
Matrix *Animator_getModelMtxArray(void *);
s32 Animator_findNode(void *, const Name *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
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

struct Animator { u8 unknown[0x80]; Matrix world; };
/* The pointer difference and multiplication by 0x30 give the record stride. */
struct Billboard {
    Name node;
    s32 mode, number;    /* number: of the node, -1: not yet looked up */
    u8 unknown[8];
};
struct BillboardList {
    Billboard *begin, *end;
    u32 size() const { return end - begin; }
};
struct ModelOverridesImpl { u8 unknown[0x50]; BillboardList *billboards; };

extern "C" {
/* matching device: the matched definitions of the first two pass these pointers as words and the last one takes no
   argument. */
void *RenderContext_getCamera(void *);
const Matrix *I3dPreparedCamera_getViewToWorld(void *);
void Animator_onModelMtxChanged(void *);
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

extern "C" void ModelOverridesImpl_turnBillboards(ModelOverridesImpl *self, Animator *animator, void *context)
{
    if (!self->billboards || self->billboards->size() == 0)
        return;

    s128 camera = (s128)I3dPreparedCamera_getViewToWorld(RenderContext_getCamera(context))->row[3].q;
    for (u32 i = 0;; i++) {
        if (i >= self->billboards->size()) {
            Animator_onModelMtxChanged(animator);
            return;
        }
        Billboard *billboard = &self->billboards->begin[i];
        if (!billboard->mode)
            continue;
        if (billboard->number < 0) {
            billboard->number = Animator_findNode(animator, &billboard->node);
            if (billboard->number < 0)
                continue;
        }

        Matrix world = animator->world;
        Matrix *node = Animator_getModelMtxArray(animator) + billboard->number;
        Matrix transformed = world * *node;
        s128 lengths = m2c_ee_vec4_bits(Length((Vec)node->row[0].q), Length((Vec)node->row[1].q),
                                        Length((Vec)node->row[2].q), 0.0f);
        s128 right, up, forward;
        if (billboard->mode == 1) {
            Vec f = NormalizeD(sub((Vec)camera, (Vec)transformed.row[3].q));
            forward = (s128)f;
            Vec r = NormalizeD(Cross((Vec)m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 0.0f), f));
            right = (s128)r;
            Vec u = NormalizeV(Cross(f, r));
            up = (s128)u;
        } else {
            Vec f = NormalizeD((Vec)SetY(sub((Vec)camera, (Vec)transformed.row[3].q), 0.0f));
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
        node->row[0].q = scaled(facing.row[0].q, Low(lengths));
        node->row[1].q = scaled(facing.row[1].q, Low(m2c_ee_prot3w(lengths)));
        node->row[2].q = scaled(facing.row[2].q, Low(m2c_ee_pcpyud(lengths, 0)));
    }
}
