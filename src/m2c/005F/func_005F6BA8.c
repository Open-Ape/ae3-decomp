#include "common.h"

s32 *func_005F7690(s32 *arg0);                      /* static */

void func_005F6BA8(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            func_005F7690(arg0);
        } while (*arg0 != *arg1);
    }
}
