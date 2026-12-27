#include "common.h"

extern s32 D_0063F900;
extern s32 D_0073A048;

/* Sets two variables to their start values, which nothing reads; nothing calls it. */
void textMemory_resetUnusedState(void) {
    D_0063F900 = 1;
    D_0073A048 = 0;
}
