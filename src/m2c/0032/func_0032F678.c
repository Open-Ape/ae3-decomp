#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
M2C_UNK func_0032FE60(s32);                         /* extern */
M2C_UNK func_0033C35C(s32, M2C_UNK);                /* extern */
M2C_UNK func_0033C3E0(void *);                      /* extern */

void func_0032F678(void *arg0)
{
  s32 new_var;
  void *temp_s1;
  new_var = *((s32 *) (((s8 *) arg0) + 0x38));
  temp_s1 = *((void **) (((s8 *) arg0) + 4));
  func_0032FE60(new_var);
  if ((*((u8 *) (((s8 *) arg0) + 0x44))) == 0)
  {
    return;
  }
  func_0033C3E0(*((void **) (((s8 *) arg0) + 0x34)));
  func_0033C35C(*((s32 *) (((s8 *) temp_s1) + 0x2E4)), 0);
}
