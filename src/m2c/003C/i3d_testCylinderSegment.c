#include "common.h"

int i3d_intersectCylinderSegment(int, int, int, int, int, int);

/* Tells whether a segment touches a cylinder; the game also uses it for a point, with start and movement equal. */
int i3d_testCylinderSegment(int a, int b, int c, int d)
{
    return i3d_intersectCylinderSegment(c, d, a, b, 0, 0) != 0;
}
