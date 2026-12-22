#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00310730(s32);                         /* extern */

void func_005718CC(void *arg0)
{
  M2C_UNK (*new_var)(void **);
  void **temp_a0;
  if (arg0)
  {
    temp_a0 = *((void ***) (((s8 *) arg0) + 0x64));
    new_var = *((M2C_UNK (**)(void **)) (((s8 *) (*temp_a0)) + 0xC));
    new_var(temp_a0);
    func_00310730(*((s32 *) (((s8 *) arg0) + 0x60)));
  }
  else
  {
    temp_a0 = *((void ***) (((s8 *) arg0) + 0x64));
    new_var = *((M2C_UNK (**)(void **)) (((s8 *) (*temp_a0)) + 0xC));
    new_var(temp_a0);
    func_00310730(*((s32 *) (((s8 *) arg0) + 0x60)));
  }
}
