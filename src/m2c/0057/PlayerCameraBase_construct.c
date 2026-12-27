#include "common.h"
#include "m2c_macros.h"
#include "game/movies/PlayerCameraBase.h"

M2C_UNK Camera_construct_base();
M2C_UNK PlayerCameraBase_resetTargetMovement(void *);
void FollowCamera_construct(void *arg0);
extern M2C_UNK PlayerCameraBase_vtable;

/* Initializes the shared camera state for player, radar and scope views, linking the owner and target and recording
 * the initial position and facing. */
void PlayerCameraBase_construct(PlayerCameraBase *self, s32 arg1, s32 arg2, s32 arg3) {
    Camera_construct_base(self, arg1);
    *(s32 *)&self->body = arg2;
    self->vtable = &PlayerCameraBase_vtable;
    FollowCamera_construct(&self->unknown_A0);
    *(s32 *)&self->target = arg3;
    self->unknown_408 = 0;
    self->unknown_40C = 0;
    self->anchored = 0;
    self->unknown_421 = 0;
    PlayerCameraBase_resetTargetMovement(self);
}
