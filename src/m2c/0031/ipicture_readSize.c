#include "common.h"

typedef struct { u8 pad[8]; s16 x; s16 y; } S;
s32 ipicture_hasMagic(S *, s32 *, s32 *);

/* Reads width and height in pixels from the head of a compressed picture; returns 0 if the data is something else. */
s32 ipicture_readSize(S *p, s32 *x, s32 *y) {
    if (!ipicture_hasMagic(p, x, y)) {
        return 0;
    }
    *x = p->x;
    *y = p->y;
    return 1;
}
