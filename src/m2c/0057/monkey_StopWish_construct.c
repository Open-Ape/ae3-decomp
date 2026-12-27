#include "common.h"

void monkey_StopWish_construct(s32 *arg0, s32 arg1, s32 arg2) {
    *arg0 = 0;
    if (arg1 & 0xFF) {
        *arg0 = 1;
    }
    if (arg2 & 0xFF) {
        *arg0 |= 2;
    }
}
