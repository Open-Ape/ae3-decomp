#include "common.h"
#include "m2c_macros.h"

/* Fills a colour with red, green, blue and alpha. No caller in the game. */
void I3dColor_set(void *arg0, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
    M2C_FIELD(arg0, f32 *, 0) = fparg0;
    M2C_FIELD(arg0, f32 *, 4) = fparg1;
    M2C_FIELD(arg0, f32 *, 8) = fparg2;
    M2C_FIELD(arg0, f32 *, 0xC) = fparg3;
}
