/* matching device: -fno-strict-aliasing orders the guard and member stores */
#include "mpeg2_stream.h"

extern "C" {
void Mpeg2Stream_update(Mpeg2Stream *, s32);
void mpeg2Stream_destroyMovie();
}

/* Moves the movie on to the given time. */
extern "C" void Mpeg2VideoChunkHandler_advance(s32, s32 time)
{
    Mpeg2Stream_update(&getMovie<mpeg2Stream_destroyMovie>(), time);
}
