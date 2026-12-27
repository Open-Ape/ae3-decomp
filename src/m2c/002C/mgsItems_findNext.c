#include "common.h"
#include "m2c_macros.h"

s32 MGSItemanEntity_findNext(void *, s128);
extern void *D_00693A58;

/* Goes on to the next item: gives its kind if the position is close enough, 0 if not, and -1 at the end of the list. */
s32 mgsItems_findNext(s128 arg0) {
    if (D_00693A58 != NULL) {
        return MGSItemanEntity_findNext(D_00693A58, arg0);
    }
    return -1;
}
