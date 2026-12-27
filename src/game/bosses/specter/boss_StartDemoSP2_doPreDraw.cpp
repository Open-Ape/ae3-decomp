/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/specter.h"
#include "game/bosses/specter_local.h"

/* A matrix that is copied as a whole. */
struct CapsuleMatrix {
    u128 x, y, z, w;
};

extern "C" {
CapsuleMatrix *Matrix_makeTranslation(CapsuleMatrix *out, u128 position);
void makeLookMatrix(CapsuleMatrix *out, u128 direction) asm("boss_makeLookMatrix");
void boss_Puppet_placeModel(PuppetModel *model);
s32 Model_setMatrix(SceneryModel *model, const CapsuleMatrix *matrix); /* puts it there */
void boss_ColorFlash_apply(boss_ColorFlash *self); /* gives the model its color */
void collision_addCapsule(s32 mask, u128 position, f32 radius, u128 height, Entity *owner, s32 number); /* in this frame others can hit a cylinder (probably) */
void boss_StartDemoSP2_doPreDraw(boss_StartDemoSP2 *self);
}

static inline CapsuleMatrix translation(u128 position)
{
    CapsuleMatrix m;
    Matrix_construct(&m);
    return *Matrix_makeTranslation(&m, position);
}

static inline CapsuleMatrix lookAlong(u128 direction)
{
    CapsuleMatrix m;
    makeLookMatrix(&m, direction);
    return m;
}

static inline CapsuleMatrix operator*(const CapsuleMatrix &a, const CapsuleMatrix &b)
{
    CapsuleMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &a, &b);
    return product;
}

/* The matrix that changes nothing. */
static inline CapsuleMatrix unitMatrix()
{
    CapsuleMatrix m;
    Matrix_construct(&m);
    s128 w = m2c_ee_pcpyud(0, m2c_ee_prot3w((s128)vuUnitW));
    s128 y = m2c_ee_pcpyud(w, 0);
    s128 x = m2c_ee_prot3w(y);
    s128 z = m2c_ee_prot3w(x);
    m.w = (u128)w;
    m.x = (u128)x;
    m.y = (u128)y;
    m.z = (u128)z;
    /* matching device: the result is a second matrix. */
    CapsuleMatrix result;
    result.x = m.x;
    result.y = m.y;
    result.z = m.z;
    result.w = m.w;
    return result;
}

/* Puts the friend and its capsule where they float: friendPlace and sway[1]. While the capsule of the player is closed, hits find
 * it as a shape (60 and 30 units, probably radius and height). Called in every frame before the capsules are drawn. */
void boss_StartDemoSP2_doPreDraw(boss_StartDemoSP2 *self)
{
    if (self->friendModel)
        boss_Puppet_placeModel(self->friendModel);
    if (self->bossState == CAPSULE_CLOSED)
        collision_addCapsule(4, (u128 &)self->origin, 60.0f, vector(0.0f, 30.0f, 0.0f, 0.0f), self, 0);

    (CapsuleMatrix &)self->friendModel->matrix =
        translation(add(self->friendPlace.value, self->sway[1].offset)) * lookAlong(self->friendDirection);
    u128 position = self->friendPlace.value;
    Puppet_setPosition(self->friendModel, &position);
    Puppet_setDirection(self->friendModel, self->friendDirection);
    {
        CapsuleMatrix place = translation(add(self->friendPlace.value, self->sway[1].offset)) * lookAlong(self->friendDirection);
        Model_setMatrix(self->capsule, &place);
    }
    {
        CapsuleMatrix place = unitMatrix();
        Model_setMatrix(self->unknown_178, &place);
    }
    boss_ColorFlash_apply(&self->flash);
}
