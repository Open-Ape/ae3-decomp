#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AD4A0;

void func_001DB944(void *arg0)
{
  void *new_var;
  new_var = arg0;
  *((s32 *) (((s8 *) new_var) + 0x18)) = 0;
  *((M2C_UNK **) (((s8 *) new_var) + 0)) = &D_006AD4A0;
  *((s32 *) (((s8 *) new_var) + 8)) = 0;
  *((s32 *) (((s8 *) new_var) + 4)) = 0;
}
