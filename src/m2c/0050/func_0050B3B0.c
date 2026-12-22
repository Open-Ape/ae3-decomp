#include "common.h"

                            /* extern */

typedef struct { s32 *f0; s32 *f4; s32 *cur; s32 *fC; s32 *end; } Q;
void func_00509F68(Q *);
void func_0050B3B0(Q *arg0) {
    if (arg0->cur != arg0->end - 1) {
        arg0->cur++;
    } else {
        func_00509F68(arg0);
    }
}
