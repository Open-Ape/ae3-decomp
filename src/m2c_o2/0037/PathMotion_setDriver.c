#include "common.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4;
typedef struct { Vec4 x, y; } Pair;
typedef struct { u8 pad[0xD0]; Pair pair; } Target;

/* Sets the name of the object whose trigger value drives the movement on trips of the boat and the roller handle. */
void PathMotion_setDriver(Target **self, Pair value)
{
    (*self)->pair = value;
}
