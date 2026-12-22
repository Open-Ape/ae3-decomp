#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */

void func_00104434(void *arg0, s32 arg1)
{
  *((s8 *) (((s8 *) arg0) + 0x78)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x68)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x6C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x60)) = arg1;
}
