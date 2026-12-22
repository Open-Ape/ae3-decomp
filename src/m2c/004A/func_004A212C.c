#include "common.h"

s32 func_004A212C(s8 *a, s8 *b) {
    while (*a == *b) {
        a++;
        b++;
        if (*a == 0) {
            return 1;
        }
    }
    return 0;
}
