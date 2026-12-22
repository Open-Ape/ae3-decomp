#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004DD718(s32, s32, M2C_UNK);           /* extern */
M2C_UNK memmove(s32, s32, M2C_UNK);                 /* extern */
extern s8 D_00647A70;
extern M2C_UNK D_00647A78;
extern M2C_UNK **D_00647A84;

void func_0020B86C(void)
{
  s32 temp_s0;
  s8 *new_var;
  s32 temp_s2;
  new_var = (s8 *) (&D_00647A78);
  func_004DD718(*((s32 *) (new_var + 0)), *((s32 *) (new_var + 4)), 0);
  temp_s2 = *((s32 *) (new_var + 0));
  temp_s0 = *((s32 *) (new_var + 4));
  memmove(temp_s2, temp_s0, 0);
  D_00647A84 = 0;
  *((s32 *) (new_var + 4)) = (s32) ((*((s32 *) (new_var + 4))) - ((((s32) (temp_s0 - temp_s2)) >> 2) * 4));
  D_00647A70 = 0;
}
