#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AD4A0;

void func_001DB928(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AD4A0;
}
