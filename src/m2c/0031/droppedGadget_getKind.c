#include "dropped_gadget.h"

/* Which of the two lies there? */
s32 droppedGadget_getKind(void) {
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies != 0)
        return DROPPED_NET;
    droppedGadget_lookUp(&D_00696CD0);
#ifdef VERSION_SCPS_15096
    return DROPPED_CLUB;
#else
    return D_00696CD0.lies != 0 ? DROPPED_CLUB : DROPPED_NOTHING;
#endif
}
