#include "dropped_gadget.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
/* matching device: the member "position" of both has a name of its own here, so that it is not loaded relative to the
   record. */
extern "C" s128 D_00696CB0, D_00696CE0;

/* The place of the gadget that lies there, or the origin. */
extern "C" s128 droppedGadget_getLandingPlace()
{
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies) {
        droppedGadget_lookUp(&D_00696CA0);
        return D_00696CB0;
    }
    droppedGadget_lookUp(&D_00696CD0);
    if (D_00696CD0.lies) {
        droppedGadget_lookUp(&D_00696CD0);
        return D_00696CE0;
    }
    return (s128)vz;
}
