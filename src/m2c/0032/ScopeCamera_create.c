#include "common.h"
#include "m2c_macros.h"

M2C_UNK ScopeCamera_construct(M2C_UNK **, M2C_UNK *, s32);
s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK D_00697010;

/* Makes the camera for the view through the player's eyes when that view begins. */
M2C_UNK **ScopeCamera_create(s32 arg0) {
    M2C_UNK **temp_v0;

    temp_v0 = operator_new(0x460);
    ScopeCamera_construct(temp_v0, &D_00697010, arg0);
    return temp_v0;
}
