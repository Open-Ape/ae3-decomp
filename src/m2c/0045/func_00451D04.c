#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B350(void *, void *);              /* extern */
M2C_UNK func_0020B3B8(void *);                      /* extern */
s128 *func_0041B800(M2C_UNK);                       /* extern */
extern M2C_UNK D_006A3B18;

s128 *func_00451D04(void *arg0)
{
  u8 sp[0x10];
  void *var_s0;
  var_s0 = arg0;
  arg0 = func_0041B800(0x14);
  func_0020B350(sp, var_s0 + 8);
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) (*((s32 *) (((s8 *) var_s0) + 4)));
  var_s0 = *((void **) (((s8 *) var_s0) + 0x10));
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006A3B18;
  func_0020B350(arg0 + 8, sp);
  *((void **) (((s8 *) arg0) + 0x10)) = var_s0;
  func_0020B3B8(sp);
  return arg0;
}
