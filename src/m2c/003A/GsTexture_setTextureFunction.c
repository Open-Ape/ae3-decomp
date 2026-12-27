#include "common.h"



/* Sets how the GS joins the texture with the color of the vertices, for example modulate or decal. No caller in the
 * game. */
void GsTexture_setTextureFunction(void *arg0, s64 arg1) {
    *(s64 *)((u8 *)arg0 + 0x10) = (*(s64 *)((u8 *)arg0 + 0x10) & ~(3LL << 35)) | (arg1 << 35);
}
