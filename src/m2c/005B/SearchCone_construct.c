#include "common.h"
#include "m2c_macros.h"

/* Fills in the space in which targets are searched: a place, a direction, kinds of objects, range in units, angle in
 * radians and height. */
void SearchCone_construct(void *arg0, s32 arg1, s128 arg2, s128 arg3, f32 fparg0, f32 fparg1, f32 fparg2) {
    M2C_FIELD(arg0, s32 *, 0x20) = arg1;
    M2C_FIELD(arg0, s128 *, 0) = arg2;
    M2C_FIELD(arg0, s128 *, 0x10) = arg3;
    M2C_FIELD(arg0, f32 *, 0x24) = fparg0;
    M2C_FIELD(arg0, f32 *, 0x28) = fparg1;
    M2C_FIELD(arg0, f32 *, 0x2C) = fparg2;
}
