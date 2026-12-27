#ifndef GAME_EFFECTS_PLACER_H
#define GAME_EFFECTS_PLACER_H

/*
 * The effects that belong to a stage: waterfalls, smoke, torches. The file of the stage lists places whose names begin with
 * "fx_"; the first value of such a place is the name of an effect. EffectPlacerEntity starts all of them when the area is made
 * and ends them when it is deleted itself.
 */

#include "game/collision/stage_object.h"
#include "game/effects/emitter.h"
#include "game/entity.h"

/* The object that has the effects. It has no functions of its own besides the constructor and the destructor. */
struct EffectPlacerEntity : Entity {
    EffectPlacerEntity();
    virtual void *query(u128 part);
    virtual ~EffectPlacerEntity() throw();
};

/* sizeof is 0x60. */

/* std::vector<EffectHandle>. */
struct EffectHandleList {
    EffectHandle *start, *finish, *limit;
};

extern "C" {
extern EffectHandleList placedEffects;

/* Called when an area is made (area system). */
EffectPlacerEntity *EffectPlacerEntity_create();
}

#endif
