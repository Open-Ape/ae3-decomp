#include "common.h"

/* Gives the first range switch that the car has touched in this frame, or 0; the monkey car learns from it on which
 * section it is. */
int CarInterface_getFirstTouched(int ***p)
{
    int **v = *p;
    return v[1] - v[0] ? v[0][0] : 0;
}
