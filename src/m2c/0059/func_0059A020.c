#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332428(void *, M2C_UNK);             /* extern */
M2C_UNK func_00351218(void *);                      /* extern */
extern M2C_UNK D_0070E6D8;

void func_0059A020(void *arg0)
{
  int new_var2;
  s32 new_var;
  void *temp_t6;
  temp_t6 = *((void **) (((s8 *) arg0) + 0x20));
  *((s32 *) (((s8 *) temp_t6) + 0x840)) = 0x24;
  *((s32 *) (0x48C + ((s8 *) temp_t6))) = (s32) ((*((s32 *) (((s8 *) temp_t6) + 0x48C))) | 0x20);
  new_var2 = 4;
  *((s8 *) (((s8 *) temp_t6) + 0x911)) = 1;
  func_00332428(temp_t6 + 0x2E8, 0);
  new_var = *((s32 *) (((s8 *) (&D_0070E6D8)) + new_var2));
  *((s32 *) (((s8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((s8 *) (&D_0070E6D8)) + 0)));
  *((s32 *) (((s8 *) arg0) + 0x30)) = (s32) new_var;
  func_00351218(arg0);
}
