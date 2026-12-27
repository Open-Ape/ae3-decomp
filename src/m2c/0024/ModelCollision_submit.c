#include "common.h"

u8 ModelCollisionImpl_submit(s32 arg0, void *owner);

/* Enters the collision meshes of a model into the collision world for this frame, with the object they belong to;
 * called from preDraw functions. */
s32 ModelCollision_submit(s32 *arg0, void *owner) {
    return ModelCollisionImpl_submit(arg0[0], owner);
}
