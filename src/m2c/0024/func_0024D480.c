#include "common.h"

void *func_0036EE74(void *, u32);
s32 func_0036EEE4(void *);

void *func_0024D480(void *arg0, void *arg1, s32 arg2) {
    if (func_0036EEE4(arg1) >= arg2) {
        return func_0036EE74(arg1, arg2);
    }
    return 0;
}
