#include "common.h"
#include "m2c_macros.h"
#include "game/entity/MagnetCameraEntity.h"

void *_Znwj(u32);
void Camera_construct_base();
void cameras_add();
void collision_addBox();
int playerCamera_find();
void *Matrix_fromQuaternion();
void EntityStateMachine_preDraw();
void Matrix_construct();
s128 simd_withW(s128, f32);
extern M2C_UNK MagnetCamera_vtable;

void MagnetCameraEntity_preDraw(MagnetCameraEntity *self) {
    u8 sp[0xA0] __attribute__((aligned(16)));
    M2C_UNK **temp_s0;
    M2C_UNK **temp_v0;
    s128 temp_s0_2;
    void *temp_s1;
    void *temp_v0_2;

    if (self->started == 0) {
        self->started = 1U;
        temp_s1 = (void *)playerCamera_find();
        temp_v0 = _Znwj(0xA0);
        M2C_FIELD(sp, s128 *, 0) = *(s128 *)&self->settings.name;
        M2C_FIELD(sp, s128 *, 0x10) = *(s128 *)((u8 *)&self->settings.name + 16);
        Camera_construct_base(temp_v0, sp);
        M2C_FIELD(temp_v0, M2C_UNK **, 0) = &MagnetCamera_vtable;
        self->camera = temp_v0;
        M2C_FIELD(temp_v0, s128 *, 0x30) = simd_withW(M2C_FIELD(temp_s1, s128 *, 0x30), 1.0f);
        temp_s0 = self->camera;
        M2C_FIELD(temp_s0, s128 *, 0x40) = simd_withW(M2C_FIELD(temp_s1, s128 *, 0x40), 1.0f);
        cameras_add(self->camera);
    }
    self->touched = 0;
    EntityStateMachine_preDraw((s32)self->states);
    temp_s0_2 = self->area.rotation;
    Matrix_construct((sp + 0x60));
    temp_v0_2 = Matrix_fromQuaternion((sp + 0x60), temp_s0_2);
    M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(temp_v0_2, s128 *, 0);
    M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(temp_v0_2, s128 *, 0x10);
    M2C_FIELD(sp, s128 *, 0x40) = M2C_FIELD(temp_v0_2, s128 *, 0x20);
    M2C_FIELD(sp, s128 *, 0x50) = M2C_FIELD(temp_v0_2, s128 *, 0x30);
    collision_addBox(1, self->area.position, (sp + 0x20), self->area.scale, self, 0x64);
}
