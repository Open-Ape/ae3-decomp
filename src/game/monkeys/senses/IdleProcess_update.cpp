/* The update of the process that walks about (senses.cpp). It matches only with -fforce-addr. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/senses.h"

namespace monkey {

/* Beside the mesh it does nothing. */
s32 IdleProcess::update(StopWish stop)
{
    if (!body->triangle)
        return PROCESS_RUNS;
    if (!task.process && WANTS_STOP(stop))
        return PROCESS_STOPPED;
    return callStep<IdleProcess>(step, this, stop);
}

}
