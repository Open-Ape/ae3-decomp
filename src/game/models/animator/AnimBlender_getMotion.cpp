/*
 * AnimBlender::getMotion for all layers. It belongs to animator.cpp.
 * matching device: -fforce-addr keeps the address of each layer apart from its offset.
 */
#include "game/models/animator_postures.h"

inline void AnimBlender::mixLayer(s32 index, I3mPosture_s *out, I3mPosture_s *sampled, s32 parts)
{
    AnimLayer_mix(&layers[index], out, sampled, parts, layers[index].time, layers[index].keep);
}

/* Each layer writes into `out` over what those before it left there. */
void AnimBlender::getMotion(I3mPosture_s *out, int parts)
{
    s32 count = 0;
    for (s32 i = 0; i < layerCount; i++) {
        AnimLayer *layer = &layers[i];
        if (count < layer->capacity)
            count = layer->capacity;
    }
    bool small = count <= SCRATCH_POSTURES;
    I3mPosture_s *postures = takePostures(small, count, __PRETTY_FUNCTION__);
    for (s32 i = 0; i < layerCount; i++)
        mixLayer(i, out, postures, parts);
    givePostures(small, postures);
}
