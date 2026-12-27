#include "common.h"
#include "m2c_macros.h"
#include "quadword_pair.h"
#include "game/entity/CounterSwitchEntity.h"

void _ZdlPv(void *);
M2C_UNK Scene_deleteModel(s32, s32);
s32 getSceneManager();
s32 SceneManager_find(s32, QuadwordPair);
M2C_UNK PathMotion_destruct(void *);
M2C_UNK CounterSwitchTrigger_destruct(void *);
extern M2C_UNK Entity_vtable;
extern M2C_UNK CounterSwitchEntity_vtable;
extern QuadwordPair D_00717680;

void CounterSwitchEntity_delete(CounterSwitchEntity *self) {
    void *temp_s0;

    self->vtable = &CounterSwitchEntity_vtable;
    temp_s0 = self->path;
    if (temp_s0 != NULL) {
        PathMotion_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    Scene_deleteModel(SceneManager_find(getSceneManager(), COPY_QUADWORD_PAIR(D_00717680)), (s32)self->model);
    CounterSwitchTrigger_destruct(&self->trigger.vtable);
    self->vtable = &Entity_vtable;
    _ZdlPv(self);
}
