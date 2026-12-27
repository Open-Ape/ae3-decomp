#include "common.h"

void collision_addBox(int, u128, u128 *, u128, int, int);

/* Enters the region as a box into the collision of this frame, so that the second camera notices when the player is in
 * it. */
void SubCameraEntityArea_addCollision(u128 *p, int x)
{
    collision_addBox(1, p[4], p + 1, p[5], x, 0);
}
