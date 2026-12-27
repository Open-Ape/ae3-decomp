#include "common.h"

typedef struct { s32 *begin; s32 *end; } Vec_006981B8;
extern Vec_006981B8 D_006981B8;

/* Goes through the list of regions without any effect; called when the debug list is switched on or off, probably the
 * rest of a removed output. */
void SpuLocalMemory_loopOverRegions(void) {
    u32 i;

    i = 0;
    goto check;
body:
    i++;
check:
    if (i < (u32) (D_006981B8.end - D_006981B8.begin)) {
        goto body;
    }
}
