#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004CEF20(s32, s32, M2C_UNK);           /* extern */
M2C_UNK memmove(s32, s32, M2C_UNK);                 /* extern */
extern M2C_UNK D_0063F980;

void func_001EE620(void)
{
  s32 temp_s0;
  s32 temp_s2;
  s32 new_var;
  s8 *new_var2;
 do { new_var2 = (s8 *) (&D_0063F980); func_004CEF20(*((s32 *) (new_var2 + 0)), *((s32 *) (new_var2 + 4)), 0); new_var = *((s32 *) (new_var2 + 0)); temp_s2 = new_var; temp_s0 = *((s32 *) (new_var2 + 4)); memmove(temp_s2, temp_s0, 0); } while (0);
  *((s32 *) (new_var2 - -4)) = (s32) ((*((s32 *) (new_var2 + 4))) - ((((s32) (temp_s0 - temp_s2)) >> 2) * 4));
}
