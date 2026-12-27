#include "common.h"
#include "m2c_macros.h"

s32 MenuKeys_get(M2C_UNK *, M2C_UNK);
extern M2C_UNK menuKeys;

/* Has the player just pressed circle, cross, triangle, square or a shoulder button? Direction buttons, START and
 * SELECT do not count. */
s32 textButtons_isAnyPressed(void) {
    return (u32) (MenuKeys_get(&menuKeys, 0) - 5) < 4U;
}
