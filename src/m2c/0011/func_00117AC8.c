#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(s32, s32, s32);               /* extern */
void (**func_00498AB8(M2C_UNK))();                  /* extern */

void func_00117AC8(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_a2;
  s32 temp_t7;
  temp_a2 = arg2 & 0xFF;
  temp_t7 = *((s32 *) (((s8 *) ((arg1 * 0x10) + arg0)) + 0xC));
  if ((*((s32 *) (((s8 *) ((arg1 * 0x10) + arg0)) - -0xC))) != 0)
  {
    temp_t7 = (arg1 * 0x10) + arg0;
    func_0027651C(*((s32 *) (((s8 *) temp_t7) + 0xC)), temp_a2, temp_a2);
  }
}
