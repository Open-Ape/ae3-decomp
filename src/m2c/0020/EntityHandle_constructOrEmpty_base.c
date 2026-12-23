#include "common.h"

extern s32 D_00647A60;

void EntityHandle_constructOrEmpty_base(void *arg0, void *arg1)
{
  s32 new_var;
  *((void **) (((s8 *) arg0) + 0)) = arg1;
  if (arg1 != 0)
  {
    new_var = D_00647A60;
    *((s32 *) (((s8 *) arg1) + 0x54)) = (s32) ((*((s32 *) (((s8 *) arg1) + 0x54))) + 1);
    *((s32 *) (((s8 *) arg0) + 4)) = (s32) new_var;
  }
}
