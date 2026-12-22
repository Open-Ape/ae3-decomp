#include "common.h"

void func_00516528(); /* static */

typedef struct { s32 pad; s32 *end; } Vec;
s32 *func_0051627C(Vec *arg0, s32 *arg1) {
    if (arg1 + 1 != arg0->end) {
        func_00516528(arg1 + 1, arg0->end, arg1, 0);
    }
    arg0->end--;
    return arg1;
}
