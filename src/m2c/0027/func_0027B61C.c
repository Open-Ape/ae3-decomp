#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0051A824();       /* extern */

void func_0027B61C(void *arg0, s32 arg1)
{
  void *new_var;
  s32 *temp_t6;
  temp_t6 = *((s32 **) (((s8 *) arg0) + 0x24));
  new_var = arg0 + 0x20;
  if (temp_t6 != (*((s32 *) (((s8 *) arg0) + 0x28))))
  {
    if (temp_t6 != 0)
    {
      *temp_t6 = arg1;
    }
    *((s32 **) (((s8 *) arg0) + 0x24)) = (s32 *) (temp_t6 + 1);
  }
  else
  {
    func_0051A824(new_var, temp_t6, &arg1);
  }
}
