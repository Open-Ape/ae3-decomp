#include "dropped_gadget.h"

/* The compiler's function for the start of the program: it runs the constructors of the two objects. */
void carryGadget_initStatics(s32 kind, s32 id)
{
    if (((id ^ 0xFFFF) | (kind ^ 1)) == 0) {
        D_00696CA0.gadget = 2;
        D_00696CA0.waits = 1;
        D_00696CA0.known = 0;
        s32 on = 1;
        DroppedGadget *club = &D_00696CD0;
        D_00696CD0.gadget = on;
        club->waits = on;
        club->known = 0;
    }
}
