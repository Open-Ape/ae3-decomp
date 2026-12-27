#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RangeCameraEntity.h"

M2C_UNK cameras_remove();
M2C_UNK EntityStateMachineHandle_destruct();
void MessagePipe_destruct();
M2C_UNK EntitySwitches_destruct();
M2C_UNK operator_delete();
M2C_UNK std_vector_s32_deallocate();
M2C_UNK RangeCameraTrigger_destruct();
extern void *Entity_vtable;
extern void *RangeCameraEntity_vtable;

void RangeCameraEntity_delete(RangeCameraEntity *self) {
    s32 temp_t7_2;
    s32 temp_t7_3;
    s32 temp_t7_4;
    void ***temp_s0;
    void ***temp_s0_2;
    void **temp_t7;

    self->vtable = &RangeCameraEntity_vtable;
    temp_s0 = self->partStates;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_s0_2 = self->states;
    if (temp_s0_2 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_2);
        operator_delete(temp_s0_2);
    }
    temp_t7 = self->target;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
    }
    cameras_remove((s32)self->camera);
    EntitySwitches_destruct(&self->f10E8);
    MessagePipe_destruct(&self->messages[0]);
    temp_t7_2 = (s32)self->othersBegin;
    std_vector_s32_deallocate(temp_t7_2, (s32) ((s32)self->othersLimit - temp_t7_2) >> 2);
    temp_t7_3 = (s32)self->leavesBegin;
    std_vector_s32_deallocate(temp_t7_3, (s32) ((s32)self->leavesLimit - temp_t7_3) >> 2);
    temp_t7_4 = (s32)self->touchesBegin;
    std_vector_s32_deallocate(temp_t7_4, (s32) ((s32)self->touchesLimit - temp_t7_4) >> 2);
    RangeCameraTrigger_destruct((u8 *)self + 0xF74);
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
