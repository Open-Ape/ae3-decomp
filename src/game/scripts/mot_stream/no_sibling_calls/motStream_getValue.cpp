/* matching device: built without sibling calls. */
#include "game/scripts/mot_stream.h"

using simd::Octaword;

extern "C" {

s32 MotStream_getValue(MotStream *self, const Octaword *name, s32 *value, f32 time);

/* A named value of the running demo. False when the demo does not have it. */
s32 motStream_getValue(const Octaword &name, s32 *value, f32 time)
{
    return MotStream_getValue(motStream, &name, value, time);
}

}
