#include "common.h"

extern f32 D_0069A4B0;

/* Sets how much a hit may miss the edges of a triangle, and when moving spheres skip an edge as too short or parallel
 * to the movement; 0.001 at the start. */
void i3d_setQueryTolerance(f32 fparg0) {
    D_0069A4B0 = fparg0;
}
