/* matching device: -mvu0-use-vf1-vf31 enables the vector math. */
#include "game/entity/MagnetCameraEntity.h"
#include "m2c_ee_packed.h"

typedef float Vec __attribute__((vector_size(16)));

struct Matrix { s128 rows[4]; };
typedef MagnetCameraEntityTransform Bounds;
struct View {
    u8 pad[0x30];
    s128 position;
};

extern "C" {
s32 isDebugDisplayOn();
void EntityTransform_drawBox(Bounds *, s128, s32);
s128 getPlayerPosition();
s128 EntityTransform_getPlaneNormal(Bounds *);
void drawDebugArrow(s128, s128, s128, s128);
View *playerCamera_find();
Matrix *EntityTransform_makeMatrix(Bounds *);
void Matrix_construct(Matrix *);
Matrix *Matrix_invert(Matrix *, const Matrix *);
s128 simd_withW(s128, f32);
s128 multiplyMatrixVector(const Matrix *, s128);
s128 Vector_withHeight(s128, f32);
void drawDebugSphere(s128, s128, f32);
void EntityStateMachine_draw(void *);
}

/* matching device: pack four scalar lanes with the EE word operations. */
static inline s128 color4(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* matching device: keep the comparison as a bool. */
static inline bool above(f32 value, f32 limit)
{
    return value > limit;
}

static inline Matrix inverse(const Matrix &m)
{
    Matrix tmp;
    Matrix_construct(&tmp);
    return *Matrix_invert(&tmp, &m);
}

static inline s128 scale(s128 v, f32 k)
{
    Vec r = (Vec)v;
    return (s128)__builtin_mips5900_vmulf(15, r, k, r);
}

static inline s128 add(s128 a, s128 b)
{
    Vec r = (Vec)b;
    return (s128)__builtin_mips5900_vadd(15, (Vec)a, r, r);
}

extern "C" void MagnetCameraEntity_draw(MagnetCameraEntity *self)
{
    if ((u8)isDebugDisplayOn()) {
        EntityTransform_drawBox(&self->plane, color4(1.0f, 0.0f, 0.0f, 1.0f), 0);
        EntityTransform_drawBox(&self->area, above(self->touchTime, 0.1f) ? color4(1.0f, 0.0f, 1.0f, 1.0f)
                                                       : color4(0.0f, 1.0f, 0.0f, 1.0f), 0);
        drawDebugArrow(getPlayerPosition(), add(getPlayerPosition(), scale(EntityTransform_getPlaneNormal(&self->plane), 20.0f)), color4(0.0f, 0.0f, 1.0f, 1.0f), color4(1.0f, 1.0f, 1.0f, 1.0f));
        s128 color = color4(1.0f, 0.0f, 0.0f, 1.0f);
        View *view = playerCamera_find();
        Matrix m = *EntityTransform_makeMatrix(&self->plane);
        Matrix inv = inverse(m);
        s128 local = multiplyMatrixVector(&inv, simd_withW(simd_withW(view->position, 1.0f), 1.0f));
        drawDebugSphere(multiplyMatrixVector(&m, Vector_withHeight(local, 0.0f)), color, 15.0f);
    }
    EntityStateMachine_draw(self->states);
}
