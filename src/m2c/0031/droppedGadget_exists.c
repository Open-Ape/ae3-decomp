#include "dropped_gadget.h"

/* Does one of the two lie there? */
s32 droppedGadget_exists(void) {
    s32 r = 0;

    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies != 0 || (droppedGadget_lookUp(&D_00696CD0), D_00696CD0.lies != 0))
        r = 1;
    return r;
}
