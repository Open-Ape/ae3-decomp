#include "common.h"

/* Returns the number between two others at a fraction from 0 to 1. */
f32 i3d_interpolateNumber(f32 fparg0, f32 fparg1, f32 fparg2) {
    return fparg0 + ((fparg1 - fparg0) * fparg2);
}
