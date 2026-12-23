#include "common.h"

extern s32 D_00647A60;

void EntityHandle_copy_construct_base(void *arg0, void **arg1)
{
  unsigned int new_var;
  void *temp_a1;
  temp_a1 = *arg1;
  *((void **) (((s8 *) arg0) + 0)) = temp_a1;
  if (temp_a1 != 0)
  {
    new_var = (s32) D_00647A60;
    *((s32 *) (((s8 *) temp_a1) + 0x54)) = (s32) ((*((s32 *) (((s8 *) temp_a1) + 0x54))) + 1);
    *((s32 *) (((s8 *) arg0) + 4)) = new_var;
  }
}
