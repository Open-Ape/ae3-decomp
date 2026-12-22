#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF33C(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(void *);                      /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00627FC0(void *, M2C_UNK *);           /* extern */
extern M2C_UNK *D_006AD780;

void func_004CF38C(M2C_UNK *arg0)
{
  u8 sp[0x10];
  M2C_UNK *var_s0;
  s32 temp_t5;
  void *temp_t6;
  void *var_s1;
  var_s0 = arg0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AD780;
  var_s1 = arg0;
  var_s1 = var_s1 + 0x14;
  temp_t6 = *((void **) (((s8 *) arg0) + 0x14));
  temp_t5 = *((s32 *) (((s8 *) temp_t6) + (-4)));
  *((s32 *) (((s8 *) temp_t6) + (-4))) = (s32) (temp_t5 - 1);
  if (temp_t5 <= 0)
  {
    func_00627FC0(temp_t6 - 0xC, sp);
  }
  func_00626C70(sp);
  func_0049C148(var_s1);
  func_001EF33C(var_s0);
  func_0041A3B0(var_s0);
}
