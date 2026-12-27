/* The update of the process that runs from an enemy (senses.cpp). It matches only with -fforce-addr. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/senses.h"

namespace monkey {

/* Beside the mesh it does nothing. */
s32 FleeProcess::update(StopWish stop)
{
    if (!body->triangle)
        return PROCESS_RUNS;
    if (!task.process && WANTS_STOP(stop))
        return PROCESS_STOPPED;
    return callStep<FleeProcess>(step, this, stop);
}

}
