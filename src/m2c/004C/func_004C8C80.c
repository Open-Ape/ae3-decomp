#include "common.h"

s32 *func_004C8CD0(s32 *arg0);                      /* static */

void func_004C8C80(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            func_004C8CD0(arg0);
        } while (*arg0 != *arg1);
    }
}
