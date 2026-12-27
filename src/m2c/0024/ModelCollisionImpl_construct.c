#include "common.h"

/* Prepares an empty list of collision meshes for the animator of a model. */
void ModelCollisionImpl_construct(void *arg0, s32 arg1)
{
  volatile short pad;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
}
