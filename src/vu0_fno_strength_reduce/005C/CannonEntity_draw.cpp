/* matching device: -mvu0-use-vf1-vf31 enables the VU0 vector builtins; -fno-strength-reduce keeps the indexed loops. */
#include "game/entity/CannonEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));
/* matching device: vf0 supplies the constant (0, 0, 0, 1). */
register Vec unit asm("vf0");

struct Matrix { s128 row[4]; };
struct Pose { s128 position, rotation, scale; Matrix matrix; };

extern "C" {
extern f32 D_006B4778;
void Matrix_construct(Matrix *);
Matrix *Matrix_multiply(Matrix *, const Matrix *, const Matrix *);
void EntityTransform_construct(Pose *);
Matrix *EntityTransform_makeUnscaledMatrix(Pose *);
Matrix *EntityTransform_makeMatrix(Pose *);
void EntityTransform_drawBox(Pose *, s128, s32);
f32 fastSin(f32);
f32 fastCos(f32);
s128 simd_withW(s128, f32);
void EntityStateMachine_draw(void *);
void drawDebugSphere(s128, s128, f32);
}

static inline s128 raw(Vec v) { return (s128)v; }
static inline Vec Mul(Vec a, Vec b) { return __builtin_mips5900_vmul(15, a, b, a); }
static inline Vec Scale(Vec v, f32 s) { return __builtin_mips5900_vmulf(15, v, s, v); }
static inline Vec Cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}
static inline Vec sumXYZ(Vec v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}
static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: move the low word to a scalar. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

/* The rotation that turns one direction into the other. */
static inline s128 Rotation(s128 from, s128 to)
{
    f32 s = __builtin_sqrtf((getX(sumXYZ(Mul((Vec)from, (Vec)to))) + 1.0f) * 2.0f);
    Vec axis = Scale(Cross((Vec)from, (Vec)to), 1.0f / s);
    return simd_withW((s128)axis, s * 0.5f);
}

static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix r;
    Matrix_construct(&r);
    Matrix_multiply(&r, &a, &b);
    return r;
}

static inline Matrix Scaling(s128 v)
{
    Matrix m;
    Matrix_construct(&m);
    Vec x = __builtin_mips5900_vsub(14, (Vec)v, (Vec)v, (Vec)v);
    Vec y = __builtin_mips5900_vsub(13, (Vec)v, (Vec)v, (Vec)v);
    Vec z = __builtin_mips5900_vsub(11, (Vec)v, (Vec)v, (Vec)v);
    m.row[0] = (s128)x;
    m.row[1] = (s128)y;
    m.row[2] = (s128)z;
    m.row[3] = (s128)unit;
    return Matrix(m);
}

/* matching device: like m2c_ee_vec4_bits, but packs the x and y lanes first. */
static inline s128 packLowFirst(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}
static inline s128 Color(f32 r, f32 g, f32 b) { return packLowFirst(r, g, b, 1.0f); }

/* Draws the parts, areas and targets for debugging. */
extern "C" void CannonEntity_draw(CannonEntity *self)
{
    EntityTransform_drawBox((Pose *)&self->transform, Color(1.0f, 1.0f, 0.0f), 0);
    Matrix world;
    Matrix_construct(&world);
    Pose *body = (Pose *)&self->body;
    Pose pose;
    EntityTransform_construct(&pose);
    pose.matrix = *EntityTransform_makeUnscaledMatrix((Pose *)&self->transform) * *EntityTransform_makeUnscaledMatrix(body) * Scaling(m2c_ee_vec4_bits(20.0f, 3.0f, 30.0f, 1.0f));
    s128 red = Color(1.0f, 0.0f, 0.0f);
    /* matching device: extra uses of the body pose keep its address in a saved register. */
    asm("" : "+r"(red) : "r"(body), "r"(body));
    EntityTransform_drawBox(&pose, red, 1);

    world = *EntityTransform_makeUnscaledMatrix((Pose *)&self->transform) * *EntityTransform_makeUnscaledMatrix(body);
    D_006B4778 += 0.01f;
    s128 forward = m2c_ee_vec4_bits(0.0f, 0.0f, 1.0f, 1.0f);
    f32 y = fastSin(self->pitch);
    f32 z = fastCos(self->pitch);
    self->barrel.rotation = Rotation(forward, m2c_ee_vec4_bits(0.0f, y, z, 1.0f));
    EntityTransform_construct(&pose);
    pose.matrix = world * *EntityTransform_makeMatrix((Pose *)&self->barrel);
    EntityTransform_drawBox(&pose, Color(0.0f, 1.0f, 0.0f), 1);

    EntityStateMachine_draw(self->states);
    for (s32 i = 0; i < 6; i++) {
        if (self->hasArea[i])
            EntityTransform_drawBox((Pose *)&self->areas[i], Color(1.0f, 0.0f, 1.0f), 0);
    }
    for (s32 i = 0; i < 6; i++) {
        if (self->hasTarget[i])
            EntityTransform_drawBox((Pose *)&self->targets[i], Color(1.0f, 0.0f, 0.0f), 0);
    }
    if ((self->frames >> 2) & 3) {
        if (self->target < 6)
            drawDebugSphere(self->targets[self->target].position.quad, Color(1.0f, 0.0f, 0.0f), 5.0f);
    }
}
