#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036F150(); /* extern */
M2C_UNK func_0036F18C();                         /* extern */
M2C_UNK *func_0041B800();             /* extern */
M2C_UNK func_005B9A94(); /* extern */
void func_005B9EA4(void *, void *);       /* extern */
extern M2C_UNK D_00698220;

void func_0036D498(M2C_UNK **arg0)
{
  s32 sp;
  M2C_UNK *sp4;
  M2C_UNK *temp_v0;
  s32 temp_s0;
  M2C_UNK **new_var;
  temp_v0 = func_0041B800(0x210);
  temp_s0 = ((u8 *) temp_v0) + 0x200;
  func_0036F150(temp_s0, 0x30, 0x18, 0);
  func_0036F18C(temp_s0);
  sp = 0;
  func_005B9A94(temp_v0, temp_s0, &sp);
  sp4 = temp_v0;
  new_var = &sp4;
  func_005B9EA4(&D_00698220, new_var);
  *arg0 = temp_v0;
}
