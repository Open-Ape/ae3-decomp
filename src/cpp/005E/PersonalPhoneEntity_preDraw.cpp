#include "game/entity/PersonalPhoneEntity.h"
#include "m2c_ee_packed.h"

/* The first effect depends on the previous query result. The second always runs. */

extern "C" {
extern void *D_0064943C;
void func_005DFC38(void *, void *, s32);
s128 func_0037E7F4(void *);
s32 func_00285774(s32, s128, f32, PersonalPhoneEntity *, s32);
s32 isDebugDisplayOn();
void func_003794F8(s128, s128, f32);
bool func_00254304(void *, s128, const f32 *);

void PersonalPhoneEntity_preDraw(PersonalPhoneEntity *self)
{
    func_005DFC38(self->modelsBegin, self->modelsEnd, 0);
    if (self->hitTime > 0.3f && self->inView)
        func_00285774(4, func_0037E7F4(self->model), 6.0f, self, 0);
    func_00285774(16, func_0037E7F4(self->model), 8.0f, self, 0);
    /* matching device: pack the two identical (0, 1) pairs with ppacw. */
    if (isDebugDisplayOn())
        func_003794F8((s128)self->position, m2c_ee_vec4_bits(0.0f, 1.0f, 0.0f, 1.0f), 5.0f);

    void *manager = D_0064943C;
    s128 position = (s128)self->position;
    f32 range = 3000.0f;
    /* matching device: written as a byte, the result is stored as it is. */
    *(u8 *)&self->inView = func_00254304(manager, position, &range);
}
}
