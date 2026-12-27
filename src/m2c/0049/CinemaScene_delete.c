#include "common.h"
#include "m2c_macros.h"
#include "game/cinema/CinemaScene.h"

M2C_UNK ProcessList_destruct();
s32 (***DebugMenuItems_get(s32, s32))(M2C_UNK);
M2C_UNK operator_delete();
M2C_UNK **cinemaState_getInstance();
extern M2C_UNK CinemaScene_vtable;
extern M2C_UNK CinemaFrameMiddle_vtable;
extern M2C_UNK SceneProcess_vtable;
extern M2C_UNK Scene_vtable;

/* Destroys the scene of the film mode and frees its memory. */
void CinemaScene_delete(CinemaScene *self) {
    M2C_UNK **var_s0;
    M2C_UNK *var_s1;

    self->vtable = &CinemaScene_vtable;
    var_s1 = &SceneProcess_vtable;
    var_s1 = &SceneProcess_vtable;
    *(M2C_UNK **)&self->second = &CinemaFrameMiddle_vtable;
    var_s0 = self;
    *(M2C_UNK **)&self->third = &SceneProcess_vtable;
    cinemaState_getInstance();
    M2C_FIELD(var_s0, M2C_UNK **, 0x10) = &SceneProcess_vtable;
    M2C_FIELD(var_s0, M2C_UNK **, 0xC) = &SceneProcess_vtable;
    ProcessList_destruct((u8 *)var_s0 + 8);
    M2C_FIELD(var_s0, M2C_UNK **, 0) = &Scene_vtable;
    operator_delete(var_s0);
    return;
}
