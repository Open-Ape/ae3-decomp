#include "common.h"

/* Converts km/h into units of the game per second, with 10 units for a meter; used for the top speeds of the vehicles. */
f32 vehicle_speedFromKmh(f32 x)
{
    return x * 2.7777774f;
}
