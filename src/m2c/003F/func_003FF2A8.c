#include "common.h"

s32 func_00400900(s32);                             /* extern */
void *func_00400920();                              /* extern */

void func_003FF2A8(s32 arg0, s32 arg1, f32 fparg0)
{
  f32 var_f20;
  s32 temp_t7;
  s32 temp_t7_2;
  void *temp_s1;
  var_f20 = fparg0;
  temp_s1 = func_00400920(arg0);
  if (func_00400900(arg0) != 0)
  {
    temp_t7 = *((s32 *) (((s8 *) temp_s1) + 0));
    if (!(temp_t7 & 0x200))
    {
      temp_t7_2 = *((s32 *) (((s8 *) temp_s1) + 0x24));
      *((s32 *) (((s8 *) temp_s1) + 0xD4)) = temp_t7_2;
      *((s32 *) (((s8 *) temp_s1) + 0)) = (s32) (temp_t7 | 0x200);
      *((s32 *) (((s8 *) temp_s1) + 0xE4)) = 0;
      *((s32 *) (((s8 *) temp_s1) + 0xD8)) = (unsigned int) temp_t7_2;
    }
    *((s32 *) (((s8 *) temp_s1) + 0xDC)) = arg1;
    if (arg1 < (*((s32 *) (((s8 *) temp_s1) + 0xD8))))
    {
      var_f20 = -var_f20;
    }
    *((f32 *) (((s8 *) temp_s1) + 0xE0)) = var_f20;
  }
}
