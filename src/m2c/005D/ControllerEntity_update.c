#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ControllerEntity.h"

M2C_UNK EntityStateMachine_update();
M2C_UNK ValueInterface_update();
M2C_UNK ValueInterface_print();
extern M2C_UNK D_007175A8;

void ControllerEntity_update(ControllerEntity *self) {
    s32 temp_s1;
    void **temp_t7;

    temp_s1 = (s32)(&self->value[0]);
    EntityStateMachine_update((s32)self->states);
    temp_t7 = (void **)self->listener;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, s32 (**)(void *, void *), 4)(temp_t7, (u8 *)temp_t7 + 0x10);
    }
    ValueInterface_update(temp_s1);
    if (self->settings.f64 != 0) {
        ValueInterface_print(temp_s1, &D_007175A8);
    }
}
