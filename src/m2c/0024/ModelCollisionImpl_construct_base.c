#include "common.h"

/* Prepares an empty list of collision meshes for the animator of a model. */
void ModelCollisionImpl_construct_base(void *arg0, s32 arg1)
{
  volatile int pad;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = (*((s32 *) (((s8 *) arg0) - -8)) = 0);
}
