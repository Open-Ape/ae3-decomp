#include "common.h"
#include "m2c_macros.h"
#include "game/entity/BarEntity.h"

M2C_UNK cameras_remove();
M2C_UNK CollisionBody_destruct();
M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
M2C_UNK operator_delete();
extern void *Entity_vtable;
extern void *BarEntity_vtable;
extern M2C_UNK D_00715B40;

void BarEntity_delete(BarEntity *self) {
    u8 sp[0x20];
    s32 temp_s0;
    void ***temp_s0_2;
    void ***temp_s0_3;
    void ***temp_s0_4;
    void **temp_a0;

    self->vtable = &BarEntity_vtable;
    if ((s32)self->model != 0) {
        temp_s0 = getSceneManager();
        Octaword_fromText(sp, &D_00715B40);
        Scene_deleteModel(SceneManager_find(temp_s0, sp), (s32)self->model);
    }
    temp_s0_2 = self->items[0];
    if (temp_s0_2 != NULL) {
        CollisionBody_destruct(temp_s0_2);
        operator_delete(temp_s0_2);
    }
    temp_s0_3 = self->items[1];
    if (temp_s0_3 != NULL) {
        CollisionBody_destruct(temp_s0_3);
        operator_delete(temp_s0_3);
    }
    temp_s0_4 = self->items[2];
    if (temp_s0_4 != NULL) {
        CollisionBody_destruct(temp_s0_4);
        operator_delete(temp_s0_4);
    }
    if ((s32)self->camera != 0) {
        temp_a0 = self->cameraTarget;
        if (temp_a0 != NULL) {
            M2C_FIELD(*temp_a0, void (**)(void **), 4)(temp_a0);
        }
        cameras_remove((s32)self->camera);
    }
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
