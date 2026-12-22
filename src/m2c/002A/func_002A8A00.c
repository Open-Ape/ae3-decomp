#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002A7E20(M2C_UNK *);                   /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK *func_0044E280(M2C_UNK);                    /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */

void func_002A8A00(void *arg0)
{
  u8 sp[0x10];
  int new_var;
  M2C_UNK *temp_v0;
  M2C_UNK *var_s0;
  M2C_UNK *var_v0;
  void *var_s1;
  var_s1 = arg0;
  temp_v0 = func_0041B800(0x210);
  var_s0 = temp_v0;
  var_v0 = ((s8 *) var_s1) + 4;
  func_002A7E20(temp_v0);
  *((M2C_UNK **) var_v0) = var_s0;
  var_s0 = func_0041B800(4);
  var_v0 = malloc(0xA0);
  if (var_v0 == 0)
  {
    var_v0 = func_0044E280(0xA0);
  }
  new_var = 0;
  *((M2C_UNK **) (((s8 *) var_s1) + new_var)) = var_s0;
  *var_s0 = (*((M2C_UNK **) (((s8 *) var_v0) + new_var)) = var_v0);
  *((M2C_UNK **) (((s8 *) var_v0) + 4)) = var_v0;
}
