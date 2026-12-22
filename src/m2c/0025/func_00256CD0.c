#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006AF3F0;

void func_00256CD0(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AF3F0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
}
