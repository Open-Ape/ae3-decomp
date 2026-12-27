#include "common.h"

/* Sets whether the alpha of the texture is used in drawing or only its color. */
void GsTexture_setUsesAlpha(void *arg0, s64 arg1) {
    *(s64 *)((u8 *)arg0 + 0x10) = (*(s64 *)((u8 *)arg0 + 0x10) & ~(1LL << 34)) | (arg1 << 34);
}
