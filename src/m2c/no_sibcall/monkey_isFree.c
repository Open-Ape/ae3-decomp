#include "common.h"

extern s8 D_0072D520;
extern s32 D_0072D528;
s32 stage_isSnakeGame(void *);
s32 StageMonkeys_isFree(s32 *, void *);

s32 monkey_isFree(void *p) {
    if (stage_isSnakeGame(p)) {
        return 1;
    }
    if (!D_0072D520) {
        D_0072D520 = 1;
        D_0072D528 = 0;
    }
    return StageMonkeys_isFree(&D_0072D528, p);
}
