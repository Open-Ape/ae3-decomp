#include "common.h"
#include "m2c_macros.h"

void func_004B3414(void *arg0)
{
  void *temp_a1;
  void *temp_a0;
  void *new_var;
  temp_a1 = *((void **) (((s8 *) arg0) + 4));
  new_var = temp_a1 + 0x90;
  temp_a0 = temp_a1 + 0xA0;
  *((void **) new_var) = temp_a0;
  (*((M2C_UNK (**)(void *, void *)) (((s8 *) (*((void **) (((s8 *) temp_a1) + 0xA0)))) + 0x5C)))(temp_a0, new_var);
}
