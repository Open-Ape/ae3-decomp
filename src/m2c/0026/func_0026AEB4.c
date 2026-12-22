#include "common.h"

void func_0026AEB4(void **arg0, s32 arg1)
{
  s8 *new_var;
  void *temp_t6;
  temp_t6 = *arg0;
  new_var = (s8 *) (((s8 *) temp_t6) + 0x10);
  *new_var = 1;
  *((s32 *) (((s8 *) temp_t6) + 0x14)) = arg1;
}
