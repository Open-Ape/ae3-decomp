#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MGSMetalEntity.h"

M2C_UNK ClutBlender_destruct();
M2C_UNK ClutBlender_release();
M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_find();
M2C_UNK Octaword_fromText();
M2C_UNK operator_delete();
M2C_UNK boss_ColorFlashBase_destruct_base();
extern s32 D_00693B1C;
extern M2C_UNK Entity_vtable;
extern M2C_UNK boss_ColorFlash_vtable;
extern M2C_UNK MGSMetalEntity_vtable;
extern M2C_UNK D_006FB448;

void MGSMetalEntity_delete(MGSMetalEntity *self) {
    u8 sp[0x20];
    s32 temp_s0;
    void *temp_s2;

    self->vtable = &MGSMetalEntity_vtable;
    temp_s2 = (u8 *)self + 0x340;
    if ((s32)self->body.model != 0) {
        temp_s0 = getSceneManager();
        Octaword_fromText(sp, &D_006FB448);
        Scene_deleteModel(SceneManager_find(temp_s0, sp), (s32)self->body.model);
    }
    if (self->blender.ready != 0) {
        ClutBlender_release(temp_s2);
    }
    D_00693B1C = 0;
    ClutBlender_destruct(temp_s2);
    *(M2C_UNK **)&self->body.hitEffect = &boss_ColorFlash_vtable;
    boss_ColorFlashBase_destruct_base(&self->body.hitEffect[0]);
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
