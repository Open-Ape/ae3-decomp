#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0015A7C0();
M2C_UNK func_0015A830();
M2C_UNK func_0015A8A0();
M2C_UNK func_0015A910();
M2C_UNK func_0015A980();
M2C_UNK func_0015A9F0();
M2C_UNK func_00208928();
s32 func_0022E32C();
s32 func_0025B980();
M2C_UNK func_0026F184();

s32 func_004DE99C(void *arg0)
{
  void *var_s1;
  void *var_s0;
  var_s0 = arg0;
  ;
  func_0026F184();
  if (func_0025B980(*((s32 *) (((s8 *) var_s0) + 0x1C))) != 0)
  {
    goto block_3;
  }
  func_00208928(((u8 *) arg0) + 8);
  return func_0022E32C();
  block_3:
  func_0015A7C0(((u8 *) arg0) + 8);

  func_0015A8A0(((u8 *) arg0) + 8);
  func_0015A910(((u8 *) arg0) + 8);
  func_0015A980(((u8 *) arg0) + 8);
  func_0015A9F0(((u8 *) arg0) + 8);
  func_0015A830(((u8 *) arg0) + 8);
  return 0;
}
