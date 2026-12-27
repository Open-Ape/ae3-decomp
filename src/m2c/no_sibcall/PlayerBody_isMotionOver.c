#include "common.h"

s32 MotionPlayer_isOver(void *);

s32 PlayerBody_isMotionOver(u8 *self) {
    u8 *a = *(u8 **)(self + 0x2E4);
    u8 *b = *(u8 **)(a + 4);
    u8 *c = *(u8 **)(b + 4);
    return MotionPlayer_isOver(*(void **)(c + 8));
}
