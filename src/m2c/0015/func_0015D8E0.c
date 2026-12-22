#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(s32 **);                      /* extern */
M2C_UNK func_0049BDAC(s32 **);                      /* extern */
s32 (***func_0015DCDC(s32 **arg0, s32 arg1))(M2C_UNK); /* static */

void func_0015D8E0(void *arg0)
{
  s32 **temp_s0;
  s32 **temp_s1;
  if ((*((s32 ***) (((s8 *) arg0) + 0x48))) != 0)
  {
    do
    {
      temp_s0 = *((s32 ***) (((s8 *) arg0) + 0x48));
      temp_s1 = *((s32 ***) (((s8 *) temp_s0) + 0x2C));
      if (temp_s0 != 0)
      {
        func_0049BDAC(temp_s0);
        func_0041A3B0(temp_s0);
      }
      *((s32 ***) (((s8 *) arg0) + 0x48)) = temp_s1;
    }
    while (temp_s1 != 0);
  }
  *((s32 ***) (((s8 *) arg0) + 0x48)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x4C)) = 0;
}
