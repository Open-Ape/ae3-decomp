#include "common.h"
#include "placeholder.h"

extern u8 D_0072BFB4;
extern u8 *D_00744CD0;

/* Gives the name of the area music that was loaded last; the loader of music samples uses it when it is called without
 * a name. */
extern "C" u8 *bgm_getAreaMusicName(void) {
    *(D_00744CD0 + FIELD(D_00744CD0, s32, -0xC)) = D_0072BFB4;
    return D_00744CD0;
}
