#include "common.h"
#include "m2c_macros.h"

extern void *D_00693CDC;

/* Puts the screen with results and extras to rest until it is opened again. */
void mgsSpecialScreen_close(void) {
    M2C_FIELD(D_00693CDC, s16 *, 0xE0) = -1;
}
