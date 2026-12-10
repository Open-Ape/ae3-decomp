#include "common.h"

extern s32 D_00635470;
extern s32 D_006496F8;

extern "C" s32 func_0022C810(void) {
  s32 var_2;
  u8 *new_var;
  u8 **new_var2;
  new_var2 = &new_var;
  new_var = (u8 *) (&D_006496F8);
  if ((D_00635470 != 0) || (((var_2 = 1, ((*((s32 *) ((*new_var2) + 4))) & 0x40) == 0)) && ((var_2 = 0, ((*((s32 *) ((*new_var2) + 0))) & 0x400) != 0))))
  {
    var_2 = 0;
    var_2 = ((*((s32 *) ((*new_var2) + 4))) & 2) != var_2;
  }
  return var_2;
}
