#include "common.h"

s32 *func_0050D26C(s32 *arg0);                      /* static */

void func_0050D21C(s32 *arg0, s32 *arg1) {
    if (*arg0 != *arg1) {
        do {
            func_0050D26C(arg0);
        } while (*arg0 != *arg1);
    }
}
