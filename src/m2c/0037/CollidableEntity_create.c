#include "common.h"
#include "m2c_macros.h"

s32 collidable_isLeftOutInChallenge();
M2C_UNK *operator_new(M2C_UNK);
M2C_UNK CollidableEntity_construct(M2C_UNK *, s32);

M2C_UNK *CollidableEntity_create(s32 arg0) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;

    var_s0 = NULL;
    if (collidable_isLeftOutInChallenge(arg0) == 0) {
        temp_v0 = operator_new(0x280);
        var_s0 = temp_v0;
        CollidableEntity_construct(temp_v0, arg0);
    }
    return var_s0;
}
