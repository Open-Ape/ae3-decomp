#include "common.h"

u8 func_001DF144(void **arg0, int arg1)
{
  u8 temp_v0;
  void *temp_t7;
  void **new_var;
  temp_t7 = *arg0;
  temp_v0 = *((u8 *) (((s8 *) temp_t7) + 4));
  new_var = &temp_t7;
  *((u8 *) (((s8 *) (*new_var)) + 4)) = arg1;
  return temp_v0;
}
