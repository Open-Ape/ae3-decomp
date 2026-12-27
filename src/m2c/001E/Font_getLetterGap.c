#include "common.h"
#include "m2c_macros.h"

/* Gap behind each letter of a font in pixels, used when a letter of measured width is placed. */
f32 Font_getLetterGap(void **arg0) {
    return M2C_FIELD(*arg0, f32 *, 0x10);
}
