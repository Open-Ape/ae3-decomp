#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityHandle_copy_construct(void *, void *);
M2C_UNK EntityHandle_destruct(void *);
s128 *func_0041B800(M2C_UNK);
extern M2C_UNK D_006A3B18;

s128 *func_00451D04(void *arg0)
{
  u8 sp[0x10];
  void *var_s0;
  var_s0 = arg0;
  arg0 = func_0041B800(0x14);
  EntityHandle_copy_construct(sp, var_s0 + 8);
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) (*((s32 *) (((s8 *) var_s0) + 4)));
  var_s0 = *((void **) (((s8 *) var_s0) + 0x10));
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006A3B18;
  EntityHandle_copy_construct(arg0 + 8, sp);
  *((void **) (((s8 *) arg0) + 0x10)) = var_s0;
  EntityHandle_destruct(sp);
  return arg0;
}
