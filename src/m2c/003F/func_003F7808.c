#include "common.h"

s32 func_003F7808(void *arg0, s32 *arg1, s32 *arg2)
{
  void *new_var;
  s32 *new_var2;
  s32 new_var4;
  void *new_var6;
  int new_var3;
  s32 new_var5;
  new_var5 = *((s32 *) (((s8 *) (new_var = arg0)) + 0x38));
  new_var6 = (new_var = arg0);
  if (new_var4)
  {
    new_var2 = arg2;
    new_var3 = 0x3C;
    *arg1 = new_var5;
    new_var4 = *((s32 *) (new_var3 + ((s8 *) new_var)));
    *new_var2 = new_var4;
  }
  else
  {
    new_var2 = arg2;
    new_var3 = 0x3C;
    *arg1 = *((s32 *) (((s8 *) new_var6) + 0x38));
    new_var3 = new_var3;
    new_var4 = *((s32 *) (new_var3 + ((s8 *) new_var)));
    *new_var2 = new_var4;
  }
 do { new_var3 = 0; return new_var3; } while (0);
}
