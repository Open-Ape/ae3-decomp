#include "common.h"
#include "m2c_macros.h"

s32 DIntr();                                        /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
extern s32 D_0064ADF0;

void func_00284614(unsigned short arg0)
{
  s32 temp_s1;
  s32 temp_v0;
  void *temp_s0;
  int new_var;
  temp_s1 = D_0064ADF0;
  temp_v0 = DIntr();
 do { temp_s0 = (((arg0 & 0xFFFF) & 7) * 8) + temp_s1; } while (0);
  *((s32 *) (((s8 *) ((((arg0 & 0xFFFF) & 7) * 8) + temp_s1)) + 0x1DC)) = 0;
  new_var = temp_v0 != 0;
  *((s32 *) (((s8 *) temp_s0) + 0x1D8)) = 0;
  if (new_var)
  {
    if ((((arg0 & 0xFFFF) & 7) * 8) + temp_s1)
    {
      func_0043FBF0();
    }
    else
    {
      func_0043FBF0();
    }
  }
}
