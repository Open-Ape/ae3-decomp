#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSDogTagEntity.h"

M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
M2C_UNK operator_delete();
extern M2C_UNK Entity_vtable;
extern M2C_UNK MGSDogTagEntity_vtable;
extern M2C_UNK D_006FA118;

void MGSDogTagEntity_delete(MGSDogTagEntity *self) {
    u8 sp[0x20];
    s32 temp_s0;

    self->vtable = &MGSDogTagEntity_vtable;
    if ((s32)self->model != 0) {
        temp_s0 = getSceneManager();
        Octaword_fromText(sp, &D_006FA118);
        Scene_deleteModel(SceneManager_find(temp_s0, sp), (s32)self->model);
    }
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
