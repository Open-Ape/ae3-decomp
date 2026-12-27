#include "common.h"

extern s32 D_0069E688;
extern s32 D_0069E68C;
s32 DIntr(void);
s32 EIntr(void);
void get_globals_init(void);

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

/* Makes sure that the thread key for exception states exists; called when a thread needs its state for the first time. */
void get_globals_init_once(void) {
    gthread_once(&D_0069E68C, get_globals_init);
    if (D_0069E688 < 0) {
        D_0069E688 = 0;
    }
}
