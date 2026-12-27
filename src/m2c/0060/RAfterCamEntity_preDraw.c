#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RAfterCamEntity.h"
void *_Znwj(u32);
void Camera_construct_base();
void cameras_add();
int playerCamera_find();
void Timer_advance(void *, f32);
s128 simd_withW(s128, f32);
extern M2C_UNK RAfterCamera_vtable;

void RAfterCamEntity_preDraw(RAfterCamEntity *self) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x20] __attribute__((aligned(16)));
    void *temp_v0;
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s2 = self;
    if (self->cameraMade == 0) {
        var_s1 = (void *)playerCamera_find();
        temp_v0 = _Znwj(0xA0);
        var_s0 = temp_v0;
        M2C_FIELD(sp, s128 *, 0) = M2C_FIELD(var_s2, s128 *, 0x60);
        M2C_FIELD(sp, s128 *, 16) = M2C_FIELD(var_s2, s128 *, 0x70);
        Camera_construct_base(temp_v0, sp);
        M2C_FIELD(var_s0, M2C_UNK **, 0) = &RAfterCamera_vtable;
        M2C_FIELD(var_s2, void **, 0xFC) = var_s0;
        M2C_FIELD(var_s0, s128 *, 0x30) = simd_withW(M2C_FIELD(var_s1, s128 *, 0x30), 1.0f);
        var_s0 = M2C_FIELD(var_s2, void **, 0xFC);
        M2C_FIELD(var_s0, s128 *, 0x40) = simd_withW(M2C_FIELD(var_s1, s128 *, 0x40), 1.0f);
        cameras_add(M2C_FIELD(var_s2, void **, 0xFC));
        M2C_FIELD(var_s2, u8 *, 0xF8) = 1U;
    }
    Timer_advance(var_s2 + 0xF0, 1.0f);
}
