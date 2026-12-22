#include "common.h"
#include "m2c_macros.h"

M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK *D_006ADA10;

void *func_00207AB4(s32 arg0, s32 arg1)
{
  M2C_UNK **temp_v0;
  unsigned char new_var;
  new_var = (s8) (arg1 & 0xFF);
  temp_v0 = func_0041B800(0xC);
  *((s32 *) (((s8 *) temp_v0) + 4)) = arg0;
  *((s8 *) (((s8 *) temp_v0) + 8)) = new_var;
  *((M2C_UNK **) (((s8 *) temp_v0) + 0)) = &D_006ADA10;
    return temp_v0;
}
