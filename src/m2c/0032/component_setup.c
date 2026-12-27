#include "common.h"
#include "m2c_macros.h"
#include "game/movies/ScopeCamera.h"

void PlayerCameraBase_construct(void *, s32, s32, s32);
s32 PlayerCameraTarget_get(s32);
extern M2C_UNK ScopeCamera_vtable;
extern M2C_UNK ScopeCameraInterface_vtable;

/* Initializes the scope camera base and its control interface for a derived object, setting the initial eye height to
 * 14.5 units. */
void ScopeCamera_construct_base(ScopeCamera *self, s32 arg1, void *arg2) {
    PlayerCameraBase_construct(self, arg1, (s32) arg2, PlayerCameraTarget_get(M2C_FIELD(arg2, s32 *, 0x40)));
    self->unknown_428 = self;
    self->blend_to = 0;
    self->vtable = &ScopeCamera_vtable;
    self->released = 0;
    self->unknown_434 = 0;
    *(s32 *)&self->blend = 0;
    self->lift = 14.5f;
    self->blend_duration = 0;
    self->blend_curve = 0;
    *(s32 *)&self->blend_value = 0;
    self->blend_from = 0;
    *(M2C_UNK **)&self->unknown_424 = &ScopeCameraInterface_vtable;
}

/* Connects the scope camera to the player's camera target and sets the initial eye height to 14.5 units when scope
 * view begins. */
void ScopeCamera_construct(ScopeCamera *arg0, s32 arg1, void *arg2) {
    PlayerCameraBase_construct(arg0, arg1, (s32) arg2, PlayerCameraTarget_get(M2C_FIELD(arg2, s32 *, 0x40)));
    arg0->unknown_428 = arg0;
    arg0->blend_to = 0;
    arg0->vtable = &ScopeCamera_vtable;
    arg0->released = 0;
    arg0->unknown_434 = 0;
    *(s32 *)&arg0->blend = 0;
    arg0->lift = 14.5f;
    arg0->blend_duration = 0;
    arg0->blend_curve = 0;
    *(s32 *)&arg0->blend_value = 0;
    arg0->blend_from = 0;
    *(M2C_UNK **)&arg0->unknown_424 = &ScopeCameraInterface_vtable;
}
