#include "common.h"
#include "m2c_macros.h"

/* Returns how many palettes a TIM2 picture has, 16 colours each for 4-bit pictures and 256 for 8-bit pictures; 0 for
 * others. No caller. */
s32 tim2_getPaletteCount(void *arg0) {
    u8 temp_t6;

    temp_t6 = M2C_FIELD(arg0, u8 *, 0x13);
    if (temp_t6 == 4) {
        return (s32) (M2C_FIELD(arg0, u16 *, 0xE) + 0xF) >> 4;
    }
    if (temp_t6 == 5) {
        return (s32) (M2C_FIELD(arg0, u16 *, 0xE) + 0xFF) >> 8;
    }
    return 0;
}
