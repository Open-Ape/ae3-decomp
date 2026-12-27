#include "common.h"
extern f32 game_pictureTime;

/* Moves the scales of the tank's sight on by one frame and fades it in or out, between 0 and 1. */
void TankAim_update(f32 *values)
{
    values[0] += game_pictureTime;
    values[1] += values[2];
    if (values[1] > 1.0f)
        values[1] = 1.0f;
    else if (values[1] < 0.0f)
        values[1] = 0.0f;
}
