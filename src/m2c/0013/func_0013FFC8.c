#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001169DC(void *, s32, s32);            /* extern */
extern s32 (***D_0063D564)(M2C_UNK);
extern s32 (*D_006A3638)(M2C_UNK **);
extern s32 (*D_006A3878)(M2C_UNK **);
extern void *D_006A59F8;
extern void *D_006A5AA4;
extern s32 (*D_006A5B48)(M2C_UNK **);
extern s32 D_007307C4;
extern M2C_UNK D_007307D0;

void func_0013FFC8(void)
{
  s32 temp_s1;
  s32 var_s0;
  var_s0 = 0;
  var_s0 = var_s0 * 4;
  temp_s1 = *((s32 *) (((s8 *) D_006A59F8) + 0x10));
  do
  {
    if ((var_s0 != D_007307C4) & ((~(*(var_s0 + (&D_007307D0)))) != 0))
    {
      func_001169DC(D_006A5AA4, var_s0, temp_s1);
    }
    var_s0 += 1;
  }
  while (var_s0 < 4);
}
