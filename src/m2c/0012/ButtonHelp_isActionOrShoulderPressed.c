#include "common.h"
#include "m2c_macros.h"

s32 MenuKeys_get();
extern M2C_UNK (**D_0062E984)();
extern M2C_UNK menuKeys;

/* Tells whether the player pressed one of the four action or four shoulder buttons; closes messages and skips parts of
 * a film. */
s32 ButtonHelp_isActionOrShoulderPressed(void) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 temp_s0_3;

    temp_s0_2 = MenuKeys_get(&menuKeys, 0) == 5;
    temp_s0_3 = temp_s0_2 | (MenuKeys_get(&menuKeys, 0) == 6);
    temp_s0 = temp_s0_3 | (MenuKeys_get(&menuKeys, 0) == 7);
    return temp_s0 | (MenuKeys_get(&menuKeys, 0) == 8);
}
