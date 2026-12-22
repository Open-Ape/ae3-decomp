#include "common.h"

s32 func_0020B470();                                /* extern */
extern s32 D_00647A60;

void *func_0020B3F4(void *arg0, void *arg1)
{
  void *temp_t6;
  s8 *new_var;
  s32 new_var2;
  if (func_0020B470(arg0) != 0)
  {
    temp_t6 = *((void **) (((s8 *) arg0) + 0));
    *((s32 *) (((s8 *) temp_t6) + 0x54)) = (s32) ((*((s32 *) (((s8 *) temp_t6) + 0x54))) - 1);
    arg0++;
    arg0--;
  }
  *((void **) (((s8 *) arg0) + 0)) = arg1;
  if (arg1 != 0)
  {
    new_var = ((s8 *) arg1) + 0x54;
    new_var2 = D_00647A60;
    *((s32 *) new_var) = (s32) ((*((s32 *) new_var)) + 1);
    *((s32 *) (((s8 *) arg0) + 4)) = (s32) new_var2;
  }
  return arg0;
}
