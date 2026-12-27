#include "common.h"

/* Takes a piece of video memory out of all four lists before its record is given back; always returns 0. */
s32 VramBlock_unlinkAll(s32 arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        VramBlock_unlink(arg0, i);
    }
    return 0;
}
