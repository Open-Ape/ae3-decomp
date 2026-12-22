#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */

void func_004B2CA8(void *arg0)
{
  void *temp_a0;
  void *temp_a1;
  void **new_var;
  temp_a1 = *((void **) (((s8 *) arg0) + 4));
  new_var = (void **) (((s8 *) temp_a1) + 0x90);
  temp_a0 = temp_a1 + 0xA0;
  *new_var = temp_a0;
  (*((M2C_UNK (**)(void *, void *)) (((s8 *) (*((void **) (((s8 *) temp_a1) + 0xA0)))) + 0x5C)))(temp_a0, temp_a1 + 0x90);
}
