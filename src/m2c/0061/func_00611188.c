#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023C3D8(s32, s128 *);                 /* extern */
M2C_UNK func_0023C898(s32, f32);                    /* extern */
f32 func_0037A6E4(void *);                          /* extern */

void func_00611188(void *arg0)
{
  s32 temp_s1;
  void *temp_a0;
  s8 *new_var;
  void *temp_a1;
  temp_a1 = *((void **) (((s8 *) arg0) + 0x14));
  temp_s1 = *((s32 *) (((s8 *) (*((void **) (((s8 *) temp_a1) + 0x2D4)))) + 0xFC));
  func_0023C3D8(temp_s1, temp_a1 + 0x2E0);
  temp_a0 = *((void **) (((s8 *) arg0) + 0x14));
  *((s32 *) (new_var = ((s8 *) temp_a0) + 0x320)) = 0;
  func_0023C898(temp_s1, func_0037A6E4(temp_a0 + 0x320));
}
