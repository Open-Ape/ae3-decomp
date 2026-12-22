#include "common.h"

void func_00256EEC(void *arg0, void *arg1)
{
  int new_var3;
  s8 *new_var2;
  s32 new_var;
  if (new_var)
  {
    new_var3 = *((s32 *) (((s8 *) arg1) + 0));
    new_var = new_var3;
    *((s32 *) (((s8 *) arg0) + 0x10)) = (s32) (*((s32 *) (((s8 *) arg1) + 4)));
    *((s32 *) ((new_var2 = (s8 *) arg0) + 0xC)) = (s32) new_var;
  }
  else
  {
    new_var3 = *((s32 *) (((s8 *) arg1) + 0));
    new_var = new_var3;
    *((s32 *) (((s8 *) arg0) + 0x10)) = (s32) (*((s32 *) (((s8 *) arg1) + 4)));
    *((s32 *) ((new_var2 = (s8 *) arg0) + 0xC)) = (s32) new_var;
  }
}
