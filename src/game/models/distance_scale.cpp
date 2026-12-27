/*
 * The size of monkeys by their distance from the camera (distance_scale.h).
 */
#include "game/models/distance_scale.h"

struct Camera;

extern "C" {
extern Camera *D_0064943C;                              /* the camera of the picture */
f32 SceneCamera_getDepth(Camera *, simd::Floats position);     /* how far a position is in front of it */

/* The settings: distances, and factors that stand for the size. */
extern f32 distanceScale_growStart, distanceScale_growEnd, distanceScale_factor;
extern f32 distanceScale_shrinkStart, distanceScale_shrinkEnd;
extern f32 monkeyScale, enemyScale;
extern u8 distanceScale_menuClosed;

f32 distanceScale_at(f32 distance)
{
    if (distance < distanceScale_growStart)
        return 1.0f;
    if (distance < distanceScale_growEnd)
        return (distance - distanceScale_growStart) / (distanceScale_growEnd - distanceScale_growStart) * (distanceScale_factor - 1.0f)
               + 1.0f;
    if (distance < distanceScale_shrinkStart)
        return distanceScale_factor;
    if (distance < distanceScale_shrinkEnd)
        return (1.0f - (distance - distanceScale_shrinkStart) / (distanceScale_shrinkEnd - distanceScale_shrinkStart))
               * distanceScale_factor;
    return 0.0f;
}

f32 distanceScale_atPosition(u128 position)
{
    return distanceScale_at(SceneCamera_getDepth(D_0064943C, (simd::Floats)position));
}

f32 getMonkeyScale()
{
    return monkeyScale;
}

f32 getEnemyScale()
{
    return enemyScale;
}

f32 distanceScale_getEnd()
{
    return distanceScale_shrinkEnd;
}

/* distanceScale_openDebugMenu stands here: distance_scale/distanceScale_openDebugMenu.cpp */

void distanceScale_emptyFunction()
{
}

s32 distanceScale_isDebugMenuOpen()
{
    return distanceScale_menuClosed ^ 1;
}

/* The debug menu calls it when it closes. */
void DistanceScaleMenuClosed_call()
{
    distanceScale_menuClosed = 1;
}

}
