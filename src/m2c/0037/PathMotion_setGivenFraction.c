#include "common.h"

f32 PathMotion_getLength(void *);
void Timer_set(f32 *, f32);

typedef struct {
    u8 pad[0x114];
    f32 value;
} Inner;

/* Tells the path from outside where to be, as a part of its length from 0 to 1; the trips of the kind BreathTrip use it. */
void PathMotion_setGivenFraction(Inner **self, f32 scale)
{
    Inner *in = *self;
    f32 out[4];
    Timer_set(out, PathMotion_getLength(self) * scale);
    in->value = out[0];
}
