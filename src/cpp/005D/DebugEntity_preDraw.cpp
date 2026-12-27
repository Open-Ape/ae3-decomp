#include "game/entity/DebugEntity.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

typedef simd::Octaword Name;

struct Matrix { s128 row[4]; };

extern "C" {
s32 ModelCollision_submit(void *, DebugEntity *);
s32 Model_setMatrix(s32, void *);
void *Model_getShapes(s32);
void *Model_getCollision(s32);
void collision_addBox(s32, s128, Matrix *, s128, DebugEntity *, s32);
s32 SensorSet_submit(void *, DebugEntity *, s32, s32);
Matrix *Matrix_fromQuaternion(Matrix *, s128);
Name Octaword_fromText(const char *);
void *EntityTransform_makeMatrix(DebugEntityTransform *);
void Matrix_construct(Matrix *);
extern const char D_00717C78[];
}

/* matching device: compare the two halves in order and keep a byte result. */
static inline bool Match(const DebugEntity *self, const Name &n)
{
    return sameName(self->settings.type.lo, n.lo) && sameName(self->settings.type.hi, n.hi);
}

extern "C" void DebugEntity_preDraw(DebugEntity *self)
{
    self->touched = false;
    self->hit = false;
    Model_setMatrix((s32)self->model, EntityTransform_makeMatrix(&self->transform));
    self->trigger.on = self->trigger.next;
    Name n = Octaword_fromText(D_00717C78);
    if (Match(self, n)) {
        Matrix copy;
        Matrix m;
        s128 rot = self->transform.rotation;
        /* matching device: pack the low pair before the high pair. */
        s128 xy = m2c_ee_ppacw_bits(10.0f, 10.0f);
        s128 zw = m2c_ee_ppacw_bits(0.0f, 10.0f);
        s128 size = m2c_ee_ppacw(zw, xy);
        Matrix_construct(&m);
        copy = *Matrix_fromQuaternion(&m, rot);
        collision_addBox(1, self->transform.position, &copy, size, self, 0);
    }
    SensorSet_submit(Model_getShapes((s32)self->model), self, -1, 0);
    ModelCollision_submit(Model_getCollision((s32)self->model), self);
}
