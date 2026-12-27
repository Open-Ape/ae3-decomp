#include "common.h"

u8 textButtons_isAnyPressed();

/* Has a button been pressed that lets a text go on after a stop inside a page? */
s32 textButtons_isGoOnPressed(void) {
    return textButtons_isAnyPressed();
}
