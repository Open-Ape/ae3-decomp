#include "common.h"

s32 func_00281994(void ****arg0)
{
  void *new_var5[2];
  void ****new_var4;
  void ***new_var3;
  new_var3 = &(*(*(new_var4 = arg0)));
  new_var5[1] = *(*new_var3);
  new_var5[0] = new_var5[1] + 8;
  return *((s32 *) new_var5[0]);
}
