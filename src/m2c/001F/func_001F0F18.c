#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(M2C_UNK **);                  /* extern */
M2C_UNK func_00626C70(M2C_UNK **);                  /* extern */
M2C_UNK func_00626D48(M2C_UNK *, M2C_UNK **);       /* extern */
void func_001EF33C(void *arg0);                     /* static */
extern M2C_UNK D_006AD6C0;
extern M2C_UNK D_006AD780;

void func_001F0F18(void *arg0)
{
  void **new_var2;
  u8 sp[0x10];
  M2C_UNK **var_s1;
  void *var_s0;
  M2C_UNK **new_var;
  void **new_var3;
  var_s0 = arg0;
  *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &D_006AD6C0;
 new_var3 = &arg0; do { var_s1 = var_s0 + 0x14; func_0041A3B0(*(new_var2 = &(*((M2C_UNK **) (((s8 *) (*new_var3)) + 0x28))))); } while (0);
  new_var2 = &var_s0;
  *(new_var = (M2C_UNK **) (((s8 *) (*new_var2)) + 0)) = &D_006AD780;
  func_00626D48((*((s32 *) (((s8 *) var_s0) + 0x14))) - 0xC, sp);
  func_00626C70(sp);
  func_0049C148(var_s1);
  func_001EF33C(var_s0);
}
