#include "common.h"
#include "m2c_macros.h"

s32 MenuKeys_get();
extern M2C_UNK menuKeys;

/* Reads the menu keys for a yes and no question: returns the selected answer when accepted, 1 for no on cancel, else -1. */
s32 mgsMemoryCheck_chooseAnswer(void *arg0) {
    s32 var_a0;

    if (MenuKeys_get(&menuKeys, 4) == 4) {
        M2C_FIELD(arg0, s32 *, 0xAC) = 1;
        goto block_2;
    }
    if (MenuKeys_get(&menuKeys, 4) == 3) {
        M2C_FIELD(arg0, s32 *, 0xAC) = 0;
        goto block_2;
    }
    if (MenuKeys_get(&menuKeys, 0) == 5) {
        var_a0 = M2C_FIELD(arg0, s32 *, 0xAC);
    } else {
        var_a0 = 1;
        if (MenuKeys_get(&menuKeys, 0) != 6) {
block_2:
            var_a0 = -1;
        }
    }
    return var_a0;
}
