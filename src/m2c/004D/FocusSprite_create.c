#include "common.h"
#include "m2c_macros.h"

M2C_UNK FocusSprite_construct(M2C_UNK **);
M2C_UNK **operator_new(M2C_UNK);

/* Makes a sprite that can grow and swing when it is chosen, in the given sprite layer; the three fortunes use it for
 * their digits, arrows and signs. */
M2C_UNK **FocusSprite_create(s32 arg0) {
    M2C_UNK **temp_v0;
    M2C_UNK **var_v0;

    temp_v0 = operator_new(0x290);
    FocusSprite_construct(temp_v0);
    var_v0 = NULL;
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x94) = arg0;
        var_v0 = temp_v0;
    }
    return var_v0;
}
