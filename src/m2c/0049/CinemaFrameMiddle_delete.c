#include "common.h"
#include "m2c_macros.h"

M2C_UNK CinemaState_construct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK CinemaFrameMiddle_vtable;
extern M2C_UNK **D_006A5A98;
extern M2C_UNK SceneProcess_vtable;

/* Destroys the middle process of a frame in the film mode and frees its memory. */
void CinemaFrameMiddle_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_v0;

    *arg0 = &CinemaFrameMiddle_vtable;
    if (D_006A5A98 == NULL) {
        temp_v0 = operator_new(0x14);
        CinemaState_construct(temp_v0);
        D_006A5A98 = temp_v0;
    }
    *arg0 = &SceneProcess_vtable;
    operator_delete(arg0);
}
