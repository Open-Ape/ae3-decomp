#include "dropped_gadget.h"

/* Lets both gadgets be looked up again. */
void droppedGadgets_forget(void) {
    D_00696CA0.known = 0;
    D_00696CD0.known = 0;
}
