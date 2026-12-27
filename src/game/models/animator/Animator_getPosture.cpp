/*
 * Animator::getPosture. It belongs to animator.cpp.
 * matching device: -fforce-addr loads the constant 1.0f through an address register.
 */
#include "game/models/animator_postures.h"

enum { NO_NODE = 0xFFFF };      /* in lists of nodes */

/* What the motions say now, one posture for each node. Nodes without a track keep what stands there. */
I3mPosture_s *Animator::getPosture()
{
    if (!initialized)
        Animator_initialize(this);
    if (postureReady == 1)
        return postures;
    if (motionCount == 1) {
        I3dMotionHandle handle = I3dMotionHandle_construct(motionIds[0]);
        s32 count = handle.motion->getTrackCount();
        bool small = count <= SCRATCH_POSTURES;
        I3mPosture_s *sampled = takePostures(small, count, __PRETTY_FUNCTION__);
        handle.motion->sample(sampled, POSTURE_ALL, times[0]);
        for (s32 i = 0; i < nodeOfTrack.entries[0]; i++) {
            u16 node = nodeOfTrack.entries[i + 1];
            if (node != NO_NODE)
                postures[node] = sampled[i];
        }
        givePostures(small, sampled);
    } else {
        blender->setTimeAndKeep(0, times[0], 1.0f);
        blender->setParts(0, ANIM_ALL);
        for (s32 i = 1; i < motionCount; i++) {
            blender->setTimeAndKeep(i, times[i], 1.0f - weights[i]);
            blender->setParts(i, parts[i]);
        }
        blender->getMotion(postures, POSTURE_ALL);
    }
    postureReady = 1;
    return postures;
}
