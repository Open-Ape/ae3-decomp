#include "common.h"

/* Puts a matrix together from four rows, that is, three axes and an offset. No caller in the game. */
void I3dMatrix_setRows(s128 *out, const s128 *a, const s128 *b, const s128 *c, const s128 *d)
{
    /* matching device: keep alternating quadword loads in t6 */
    register s128 row0 __asm__("t6") = *a;
    out[0] = row0;
    out[1] = *b;
    /* matching device: keep alternating quadword loads in t6 */
    register s128 row2 __asm__("t6") = *c;
    out[2] = row2;
    out[3] = *d;
}
