#include "common.h"

/* Gives back the video memory of a palette and returns 0; the counterpart of clearing it. No caller in the game. */
s32 GsPalette_release(void **arg0) {
    GsPalette_releaseVram(arg0);
    return 0;
}
