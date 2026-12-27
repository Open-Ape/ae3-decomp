#include "common.h"

u8 textButtons_isAnyPressed();

/* Has a button been pressed that shows the rest of the text faster? */
s32 textButtons_isHurryPressed(void) {
    return textButtons_isAnyPressed();
}
