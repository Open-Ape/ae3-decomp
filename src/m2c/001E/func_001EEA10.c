#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(M2C_UNK *, s32);              /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK *func_0044E280(M2C_UNK);                    /* extern */
M2C_UNK *malloc(M2C_UNK);                           /* extern */
extern M2C_UNK D_006AD7B8;

void func_001EEA10(M2C_UNK *arg0)
{
  u8 sp[0x10];
  M2C_UNK *temp_s0;
  unsigned char new_var;
  M2C_UNK *var_v0;
  func_001EF084(arg0, func_003705AC());
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = (M2C_UNK *) (&D_006AD7B8);
  temp_s0 = func_0041B800(8);
  var_v0 = malloc(0xC);
  new_var = 0;
  if (var_v0 == new_var)
  {
    var_v0 = func_0044E280(0xC);
  }
  *((M2C_UNK **) (((s8 *) arg0) + 0x14)) = temp_s0;
  *((M2C_UNK **) (((s8 *) temp_s0) + new_var)) = var_v0;
 do { *((s32 *) (((s8 *) temp_s0) + 4)) = new_var; *((M2C_UNK **) (((s8 *) var_v0) + 4)) = var_v0; } while (new_var);
  *((M2C_UNK **) (((s8 *) var_v0) + new_var)) = var_v0;
}
