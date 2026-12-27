#include "common.h"

int i3d_intersectCylinderLine(int, int, int, int, int, int);

/* Tells whether an endless line touches a cylinder. */
int i3d_testCylinderLine(int a, int b, int c, int d)
{
    return i3d_intersectCylinderLine(c, d, a, b, 0, 0) != 0;
}
