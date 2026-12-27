#include "common.h"

int i3d_intersectCylinderRay(int, int, int, int, int, int);

/* Tells whether a ray touches a cylinder. */
int i3d_testCylinderRay(int a, int b, int c, int d)
{
    return i3d_intersectCylinderRay(c, d, a, b, 0, 0) != 0;
}
