#include "dropped_gadget.h"

typedef float Vec __attribute__((vector_size(16)));
register Vec vz asm("vf0");
/* matching device: the member "unk20" of both has a name of its own here, so that it is not loaded relative to the
   record. */
extern "C" s128 D_00696CC0, D_00696CF0;

/* The second vector of the gadget that lies there, or the origin. */
extern "C" s128 func_00317038()
{
    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.lies) {
        func_0057BA00(&D_00696CA0);
        return D_00696CC0;
    }
    func_0057BA00(&D_00696CD0);
    if (D_00696CD0.lies) {
        func_0057BA00(&D_00696CD0);
        return D_00696CF0;
    }
    return (s128)vz;
}
