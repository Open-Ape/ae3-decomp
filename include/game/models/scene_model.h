#ifndef GAME_MODELS_SCENE_MODEL_H
#define GAME_MODELS_SCENE_MODEL_H

/* What the sources of the scene need for its lists of models. */

#include "game/models/remora_object.h"
#include "game/models/scene.h"

typedef SceneVector<Model *>::Place ModelPlace;
struct DrawnFirst {};       /* the order for std::sort */

/* Whether a is drawn before b. */
static inline bool isBefore(const Model *a, const Model *b)
{
    s32 difference = a->order - b->order;
    if (difference != 0)
        return difference > 0;
    return b < a;
}

#endif
