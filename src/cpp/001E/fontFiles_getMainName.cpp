#include "common.h"
#include "placeholder.h"

extern "C" u8 *D_0063F968;
extern u8 D_0072BFB4;

/* File name of the main font of the language, which every new letter style takes over. */
extern "C" u8 *fontFiles_getMainName(void) {
    u8 *temp_12;
    u8 *temp_15;

    temp_12 = D_0063F968;
    temp_15 = FIELD(temp_12, u8 *, 0);
    *(temp_15 + FIELD(temp_15, s32, -0xC)) = D_0072BFB4;
    return FIELD(temp_12, u8 *, 0);
}
