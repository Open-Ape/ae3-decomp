#include "game/entity/PersonalPhoneEntity.h"
#include "m2c_ee_packed.h"

/* The first effect depends on the previous query result. The second always runs. */

extern "C" {
extern void *D_0064943C;
void EntityModels_preDraw(void *, void *, s32);
s128 EntityModel_getPosition(void *);
s32 collision_addSphere(s32, s128, f32, PersonalPhoneEntity *, s32);
s32 isDebugDisplayOn();
void drawDebugSphere(s128, s128, f32);
bool SceneCamera_isVisible(void *, s128, const f32 *);

void PersonalPhoneEntity_preDraw(PersonalPhoneEntity *self)
{
    EntityModels_preDraw(self->modelsBegin, self->modelsEnd, 0);
    if (self->hitTime > 0.3f && self->inView)
        collision_addSphere(4, EntityModel_getPosition(self->model), 6.0f, self, 0);
    collision_addSphere(16, EntityModel_getPosition(self->model), 8.0f, self, 0);
    /* matching device: pack the two identical (0, 1) pairs with ppacw. */
    if (isDebugDisplayOn())
        drawDebugSphere(self->position, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f), 5.0f);

    void *manager = D_0064943C;
    s128 position = self->position;
    f32 range = 3000.0f;
    /* matching device: written as a byte, the result is stored as it is. */
    *(u8 *)&self->inView = SceneCamera_isVisible(manager, position, &range);
}
}
