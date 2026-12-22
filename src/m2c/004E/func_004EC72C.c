#include "common.h"

s32 *func_004EC72C(s32 *arg0, s32 arg1, s32 *arg2) {
    for (; arg1 != 0; --arg1, ++arg0) {
        *arg0 = *arg2;
    }
    return arg0;
}
