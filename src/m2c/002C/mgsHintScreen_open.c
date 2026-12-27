#include "common.h"
#include "m2c_macros.h"

M2C_UNK screenFade_fromBlack(f32);
void mgsHintScreen_resetBorder();
extern void *D_00693A18;

/* Opens the hint screen from the title or the pause menu. */
void mgsHintScreen_open(void)
{
    M2C_FIELD(D_00693A18, s32 *, 0x1A4) = 0;
    M2C_FIELD(D_00693A18, s16 *, 0x198) = 0;
    mgsHintScreen_resetBorder(M2C_FIELD(D_00693A18, s32 *, 0x184), D_00693A18 + 0x20);
    screenFade_fromBlack(0.3f);
}
