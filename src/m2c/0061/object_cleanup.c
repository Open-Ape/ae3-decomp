#include "common.h"
#include "m2c_macros.h"
#include "game/entity/SubCameraEntity.h"

void Scene_removeSubScreen(s32, void *);
s32 getSceneManager();
s32 SceneManager_getFirst(s32);
void std_destroyPointers_Octaword(s32, s32, M2C_UNK);
void std_deallocate_Octaword(s32, s32);
void SubCameraTrigger_destruct(void *);
void vector_destroyRange_SubCameraEntityArea(s32, s32, M2C_UNK);
void vector_free_SubCameraEntityArea(s32, s32);
extern M2C_UNK Entity_vtable;
extern M2C_UNK SubCameraEntity_vtable;
void _ZdlPv(void *);

void SubCameraEntity_destruct(SubCameraEntity *self) {
    s32 temp_t6;
    s32 temp_t7;

    self->vtable = &SubCameraEntity_vtable;
    Scene_removeSubScreen(SceneManager_getFirst(getSceneManager()), &self->interface.vtable);
    SubCameraTrigger_destruct((u8 *)self + 0xC8);
    std_destroyPointers_Octaword((s32)self->targets.begin, (s32)self->targets.end, 0);
    temp_t7 = (s32)self->targets.begin;
    std_deallocate_Octaword(temp_t7, (s32) ((s32)self->targets.limit - temp_t7) >> 5);
    vector_destroyRange_SubCameraEntityArea((s32)self->areas.begin, (s32)self->areas.end, 0);
    temp_t6 = (s32)self->areas.begin;
    vector_free_SubCameraEntityArea(temp_t6, ((s32) ((s32)self->areas.limit - temp_t6) >> 5) * 0xAAAAAAAB);
    self->vtable = &Entity_vtable;
}

void SubCameraEntity_delete(SubCameraEntity *arg0) {
    s32 temp_t6;
    s32 temp_t7;

    arg0->vtable = &SubCameraEntity_vtable;
    Scene_removeSubScreen(SceneManager_getFirst(getSceneManager()), &arg0->interface.vtable);
    SubCameraTrigger_destruct((u8 *)arg0 + 0xC8);
    std_destroyPointers_Octaword((s32)arg0->targets.begin, (s32)arg0->targets.end, 0);
    temp_t7 = (s32)arg0->targets.begin;
    std_deallocate_Octaword(temp_t7, (s32) ((s32)arg0->targets.limit - temp_t7) >> 5);
    vector_destroyRange_SubCameraEntityArea((s32)arg0->areas.begin, (s32)arg0->areas.end, 0);
    temp_t6 = (s32)arg0->areas.begin;
    vector_free_SubCameraEntityArea(temp_t6, ((s32) ((s32)arg0->areas.limit - temp_t6) >> 5) * 0xAAAAAAAB);
    arg0->vtable = &Entity_vtable;
    _ZdlPv(arg0);
}
