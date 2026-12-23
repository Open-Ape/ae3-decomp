#include "common.h"

extern s32 D_0069E688;
extern s32 D_0069E68C;
s32 DIntr(void);
s32 EIntr(void);
void func_0041A830(void);

static inline s32 gthread_once(s32 *once, void (*func)(void)) {
    s32 done = 0;
    s32 st = DIntr();

    if (*once == 0) {
        *once = 1;
        done = 1;
    }
    if (st) {
        EIntr();
    }
    if (done) {
        func();
    }
    return 0;
}

void func_0041A868(void) {
    gthread_once(&D_0069E68C, func_0041A830);
    if (D_0069E688 < 0) {
        D_0069E688 = 0;
    }
}
