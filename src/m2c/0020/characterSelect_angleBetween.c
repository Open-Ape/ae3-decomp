#include "common.h"

f32 atan2f(f32, f32);

/* The angle in radians from one point of the ground to another, used to turn the camera and the two characters. */
f32 characterSelect_angleBetween(f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    return atan2f(fparg0 - fparg2, fparg1 - fparg3);
}
