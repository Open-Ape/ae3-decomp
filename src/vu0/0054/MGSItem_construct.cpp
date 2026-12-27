/* Places a marker on the ground below the given point and creates its model. */
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: VU0 constant register */
register Vec unit asm("vf0");

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};

struct Matrix {
    s128 r[4];
    Matrix() throw();
};

struct Ray {
    Vec point, normal;
    u8 pad[12];
    u8 hit;
};

struct Model;
struct Node {
    union { Vec position; s128 positionBits; };
    Vec offset;     /* 10 */
    Node *next;     /* 20 */
    Model *model;   /* 24 */
    s32 id;         /* 28 */
    s32 timer;      /* 2C */
    f32 angle;      /* 30 */
    s32 flags;      /* 34 */
};

extern "C" {
extern const Name D_006FA7F0;
void LineHit_constructAnyRadius(Ray *, Vec, Vec, f32, void *, s32, s32) throw();
s128 simd_Vector_make(f32, f32, f32, f32) throw();
f32 fastSin(f32) throw();
f32 fastCos(f32) throw();
void *getSceneManager() throw();
void *SceneManager_find(void *, Name) throw();
Model *Scene_createModel(void *, const Name &, const Matrix &, s32) throw();
void Model_setLevelRange(Model *, s32, f32, f32) throw();
void MGSItem_construct(Node *self, s128 position, const Name &kind, s32 id, s32 flags);
}

static inline s128 bits(Vec a) { return (s128)a; }
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec sub(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 f) { return __builtin_mips5900_vmulf(15, a, f, a); }

static inline Vec unitY()
{
    /* The subtract sets XZW. The add then sets Y. */
    Vec v;
    v = __builtin_mips5900_vsub(13, unit, unit, v);
    return __builtin_mips5900_vaddbc(2, unit, unit, 8, v);
}

static inline Vec point(Vec v)
{
    /* matching device: interleave the new W with the original Z. */
    s128 t = m2c_ee_ppacw_bits(1.0f, v);
    return (Vec)m2c_ee_pcpyld(m2c_ee_prot3w(t), (s128)v);
}

/* matching device: ppacw takes the float bits, X and Y first. */
static inline s128 row(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* Rotation about the Y axis. */
static inline void setRotation(Matrix &m, f32 a)
{
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    m2c_ee_v4si r0 = (m2c_ee_v4si)row(c, 0.0f, -s, 0.0f);
    m2c_ee_v4si r1 = (m2c_ee_v4si)simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    m2c_ee_v4si r2 = (m2c_ee_v4si)simd_Vector_make(s, 0.0f, c, 0.0f);
    m2c_ee_v4si r3 = (m2c_ee_v4si)simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0] = (s128)r0;
    m.r[1] = (s128)r1;
    m.r[2] = (s128)r2;
    m.r[3] = (s128)r3;
}

void MGSItem_construct(Node *self, s128 position, const Name &kind, s32 id, s32 flags)
{
    Matrix m;
    Ray ray;
    self->positionBits = position;
    self->offset = scale(unitY(), 2.0f);
    self->id = id;
    self->timer = -1;
    self->angle = 0.0f;
    self->flags = flags;
    LineHit_constructAnyRadius(&ray, add((Vec)position, scale(unitY(), 5.0f)), sub((Vec)position, scale(unitY(), 100.0f)), 0.0f, 0, 0, 0);
    if (ray.hit) {
        self->position = point(ray.point);
        setRotation(m, self->angle);
        m.r[3] = bits(add(self->position, self->offset));
        self->model = Scene_createModel(SceneManager_find(getSceneManager(), D_006FA7F0), kind, m, 0);
        Model_setLevelRange(self->model, 0, 0.0f, 600.0f);
    }
}
