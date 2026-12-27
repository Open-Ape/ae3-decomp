#include "common.h"

u8 textButtons_isAnyPressed();

/* Has a button been pressed that goes on to the next page of a text? */
s32 textButtons_isNextPagePressed(void) {
    return textButtons_isAnyPressed();
}
