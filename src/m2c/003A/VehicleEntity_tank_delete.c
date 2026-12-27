#include "common.h"
#include "m2c_macros.h"

s32 EffectHandle_isAlive();
M2C_UNK EffectHandle_stop();
M2C_UNK cameras_remove();
M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_getFirst();
M2C_UNK VehicleEntity_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK VehicleEntity_tank_vtable;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleEntity_tank_vtable;
    temp_s0 = arg0 + 0xB50;
    Scene_deleteModel(SceneManager_getFirst(getSceneManager()), M2C_FIELD(arg0, s32 *, 0xA30));
    cameras_remove(M2C_FIELD(arg0, s32 *, 0xA60));
    if (EffectHandle_isAlive(temp_s0) == 0) {
        goto block_2;
    }
    EffectHandle_stop(temp_s0, 3);
block_2:
    VehicleEntity_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
    return;
}

void VehicleEntity_tank_destruct_base(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_tank_destruct(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_tank_delete(void *arg0) {
    destroy(arg0, 1);
}
