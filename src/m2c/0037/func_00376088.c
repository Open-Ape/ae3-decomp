#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(void *);                      /* extern */
M2C_UNK func_005D8B84(s32, s32, M2C_UNK);           /* extern */
M2C_UNK func_005D95CC(void *);                      /* extern */
M2C_UNK func_005D9660(s32);                         /* extern */
extern M2C_UNK D_006B4F20;

void func_00376088(void *arg0)
{
  void *new_var;
  s8 **new_var3;
  void *temp_s0;
  s8 *new_var2;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B4F20;
  temp_s0 = *((void **) (((s8 *) arg0) + 4));
  if (temp_s0 != 0)
  {
    new_var = temp_s0;
    new_var2 = ((s8 *) temp_s0) + 0xC;
    new_var3 = &new_var2;
    func_005D8B84(*((s32 *) (*new_var3)), *((s32 *) (((s8 *) new_var) + 0x10)), 0);
    func_005D9660(temp_s0 + 0xC);
    func_005D95CC(temp_s0);
    func_0041A3B0(new_var);
  }
}
