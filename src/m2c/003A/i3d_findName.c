#include "common.h"

s32 strcmp(s32, s32);

/* Searches a text in an array of name addresses and returns its index, or -1; used for the names of a model. */
s32 i3d_findName(s32 *arg0, u32 arg1, s32 arg2) {
    u32 i;

    for (i = 0; i < arg1; i++) {
        if (strcmp(arg0[i], arg2) == 0) {
            return i;
        }
    }
    return -1;
}
