#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerCameraTarget_destruct(M2C_UNK *);
extern M2C_UNK D_00742010;

void PlayerCameraTarget_destroyStatic(void) {
    PlayerCameraTarget_destruct(&D_00742010);
}
