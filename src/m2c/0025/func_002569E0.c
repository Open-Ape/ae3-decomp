#include "common.h"
#include "m2c_macros.h"

s32 func_0042BDA0(M2C_UNK *, M2C_UNK, M2C_UNK *, M2C_UNK *); /* extern */
extern M2C_UNK D_006EB8C8;

void func_002569E0(s32 arg0, M2C_UNK *arg1)
{
  unsigned long long new_var;
  s32 temp_v0;
  void *temp_t5;
  temp_v0 = func_0042BDA0(arg0 + 0x64, 0x100, &D_006EB8C8, arg1);
  ;
  new_var = temp_v0;
  if ((*((s8 *) (((s8 *) (new_var + arg0)) + 0x63))) != 0x2F)
  {
    if (temp_v0 < 0xFF)
    {
      *((s8 *) (((s8 *) (new_var + arg0)) + 0x64)) = 0x2F;
      *((s8 *) (((s8 *) (temp_v0 + arg0)) + 0x65)) = 0;
    }
  }
}
