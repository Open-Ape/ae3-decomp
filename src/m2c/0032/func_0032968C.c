#include "common.h"

s32 func_00350970();                                /* extern */

s32 func_0032968C(s32 arg0, s32 arg1) {
    s32 v = 7;

    if (arg1 == 1) {
        v = 8;
    } else if (arg1 == 2) {
        v = 9;
    } else if (arg1 == 3) {
        v = 10;
    } else if (arg1 == 4) {
        v = (func_00350970() == 0) ? 10 : 9;
    }
    return v;
}
