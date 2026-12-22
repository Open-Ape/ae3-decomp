#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_00626C68(void *);                      /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(s32, M2C_UNK *);              /* extern */
extern M2C_UNK *D_006AD748;
extern M2C_UNK *D_006AD780;

void func_004CF14C(M2C_UNK *arg0)
{
  u8 sp[0x10];
  M2C_UNK *var_s0;
  s8 *new_var2;
  M2C_UNK **new_var3;
  s8 *new_var;
  void *var_s1;
  void *var_s2;
  new_var3 = &arg0;
  var_s0 = *new_var3;
  new_var2 = ((s8 *) arg0) + 0x28;
  new_var = var_s0;
  *((M2C_UNK **) (((s8 *) new_var) + 0)) = &D_006AD748;
  var_s1 = new_var + 0x28;
  var_s2 = new_var + 0x14;
  func_00626D48((*((s32 *) new_var2)) - 0xC, sp);
  func_00626C70(sp);
  new_var = ((s8 *) new_var) + 0;
  func_00626C68(var_s1);
  *((M2C_UNK **) new_var) = &D_006AD780;
  func_00626D48((*((s32 *) (((s8 *) new_var) + 0x14))) - 0xC, sp);
  func_00626C70(sp);
  func_0049C148(var_s2);
  func_001EF33C(new_var);
}
