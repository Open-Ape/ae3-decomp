#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct { Vec4 x, y; } Pair;
typedef struct { u8 pad[0xF0]; Pair pair; } Target;

/* Sets the name of the object whose trigger starts the trip; without a name round, loop and one way trips start at
 * once, TriggerTrip never. */
void PathMotion_setStartTrigger(Target **self, Pair value)
{
    (*self)->pair = value;
}
