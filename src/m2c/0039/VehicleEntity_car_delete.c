#include "common.h"
#include "m2c_macros.h"

M2C_UNK cameras_remove();
M2C_UNK Scene_deleteModel();
s32 getSceneManager();
s32 SceneManager_getFirst();
M2C_UNK LayoutSet_destruct();
M2C_UNK VehicleSound_destruct();
M2C_UNK SkidMark_destruct();
M2C_UNK VehicleEntity_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK WatchedTarget_vtable;
extern M2C_UNK VehicleEntity_car_vtable;

static inline __attribute__((always_inline)) void destroy(void *arg0, int release) {
    void *temp_a0;

    temp_a0 = M2C_FIELD(arg0, void **, 0xB80);
    M2C_FIELD(arg0, M2C_UNK **, 0) = &VehicleEntity_car_vtable;
    M2C_FIELD(temp_a0, s32 *, 0x8C) = 0;
    cameras_remove(temp_a0);
    Scene_deleteModel(SceneManager_getFirst(getSceneManager()), M2C_FIELD(arg0, s32 *, 0xA20));
    VehicleSound_destruct(arg0 + 0xD60);
    VehicleSound_destruct(arg0 + 0xD30);
    VehicleSound_destruct(arg0 + 0xD00);
    SkidMark_destruct(arg0 + 0xB88);
    SkidMark_destruct(arg0 + 0xB84);
    M2C_FIELD(arg0, M2C_UNK **, 0xAE0) = &WatchedTarget_vtable;
    LayoutSet_destruct(arg0 + 0xA3C);
    VehicleEntity_destruct_base(arg0);
    if (release)
        operator_delete(arg0);
    return;
}

void VehicleEntity_car_destruct_base(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_car_destruct(void *arg0) {
    destroy(arg0, 0);
}

void VehicleEntity_car_delete(void *arg0) {
    destroy(arg0, 1);
}
