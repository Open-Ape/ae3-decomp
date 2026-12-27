#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;
extern u8 *D_00744D48;

/* Returns the name of the loaded set of stage sounds, an empty text if there is none; not used. */
extern "C" u8 *stageSounds_getLoadedName(void) {
    *(D_00744D48 + FIELD(D_00744D48, s32, -0xC)) = D_0072BFB4;
    return D_00744D48;
}
