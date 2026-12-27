#include "common.h"

/* Gives back the video memory of a texture and returns 0; the counterpart of clearing it. No caller in the game. */
s32 GsTexture_release(void **arg0) {
    GsTexture_releaseVram(arg0);
    return 0;
}
