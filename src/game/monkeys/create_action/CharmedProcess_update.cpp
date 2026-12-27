/*
 * The update of CharmedProcess (charmed.h). It stands apart from create_action.cpp because it matches only with -fforce-addr.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/monkeys/charmed.h"
#include "game/monkeys/monkey.h"
#include "game/monkeys/world.h"

using namespace simd;

namespace monkey {

/* At the end it gets its own eyes back. */
s32 CharmedProcess::update(StopWish stop)
{
    if (!task.process && WANTS_STOP(stop)) {
        static const Step first = &CharmedProcess::fallInLove;
        if (isNotAt(first)) {
            Body *body = this->body;
            const Profile *profile = body->profile;
            Model *model = body->model;
            const Octaword *eyes = &profile->parts_eye;
            if (!(u8)isEmptyName(eyes->lo, profile->parts_eye.hi))
                Puppet_attachModel(model, *eyes);
            Puppet_detachModel(model, &(const Octaword &)NAME("ape_nrm_eyeheart_b"));
        }
        return PROCESS_STOPPED;
    }
    Step &current = step;
    return (this->*current)(stop);
}

}
