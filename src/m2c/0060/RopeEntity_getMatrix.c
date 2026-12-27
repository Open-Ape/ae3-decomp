#include "m2c_ee_packed.h"
#include "common.h"
#include "name_compare.h"
#include "m2c_macros.h"
#include "game/entity/RopeEntity.h"

extern s128 D_0071C3B0;

s32 RopeEntity_getMatrix(RopeEntity *self, s128 arg1, void *arg2) {
    if (sameName(arg1, D_0071C3B0)) {
        M2C_FIELD(arg2, s128 *, 0) = (s128) self->playerMatrix[0];
        M2C_FIELD(arg2, s128 *, 0x10) = (s128) self->playerMatrix[1];
        M2C_FIELD(arg2, s128 *, 0x20) = (s128) self->playerMatrix[2];
        M2C_FIELD(arg2, s128 *, 0x30) = (s128) self->playerMatrix[3];
        return 1;
    }
    return 0;
}
