#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ControlTowerEntity.h"

M2C_UNK operator_delete();
M2C_UNK vector_free_Entity();
extern void *D_006999C0;
extern void *Entity_vtable;
extern void *ControlTowerEntity_vtable;

void ControlTowerEntity_delete(ControlTowerEntity *self) {
    s32 temp_t6;

    self->vtable = &ControlTowerEntity_vtable;
    temp_t6 = (s32)self->begin;
    D_006999C0 = NULL;
    vector_free_Entity(temp_t6, (s32) ((s32)self->limit - temp_t6) >> 2);
    self->vtable = &Entity_vtable;
    operator_delete(self);
    return;
}
