#include "common.h"
#include "m2c_macros.h"

/* Sets the gap that is added behind each letter of a font, in pixels; 2 is the usual value. */
void Font_setLetterGap(void **arg0, f32 fparg0) {
    M2C_FIELD(*arg0, f32 *, 0x10) = fparg0;
}
