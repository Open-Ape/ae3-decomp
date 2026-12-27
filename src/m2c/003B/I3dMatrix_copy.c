#include "common.h"



/* Copies a matrix, for example into a packet; source and target may overlap. */
/* libvu0 sceVu0CopyMatrix: m0 = m1 */
void I3dMatrix_copy(u128 *m0, u128 *m1)
{
    u128 a, b, c, d;
    a = m1[0];
    b = m1[1];
    c = m1[2];
    d = m1[3];
    m0[0] = a;
    m0[1] = b;
    m0[2] = c;
    m0[3] = d;
}
