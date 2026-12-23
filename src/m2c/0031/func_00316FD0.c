#include "dropped_gadget.h"

/* Does one of the two lie there? */
s32 func_00316FD0(void) {
    s32 r = 0;

    func_0057BA00(&D_00696CA0);
    if (D_00696CA0.lies != 0 || (func_0057BA00(&D_00696CD0), D_00696CD0.lies != 0))
        r = 1;
    return r;
}
