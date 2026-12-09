#include "common.h"

extern s32 D_006EBD00;
extern s32 D_006EBD20;
extern "C" s32 func_00252C18(...);
extern "C" s32 func_00252C70(...);
extern "C" s32 func_00252CF0(...);
extern "C" u8 *func_00252D10(...);
extern "C" s32 func_00252D28(...);
extern "C" s32 func_00252E1C(...);

extern "C" void func_0025D55C(u8 *arg0, s32 arg1, s32 arg2) {
  int new_var2;
  s32 *var_18;
  s32 temp_16;
  u8 *temp_2;
  unsigned int new_var;
  *((s32 *) (((u8 *) arg0) + 4)) = arg2;
  if (!(new_var = arg1))
  {
    var_18 = &D_006EBD00;
  }
  else
  {
    var_18 = &D_006EBD20;
  }
  temp_16 = func_00252E1C();
  *((s32 *) (((u8 *) arg0) + 0)) = func_00252C70(temp_16, var_18, func_00252C18(func_00252E1C()), 0x40, -1, -1);
  new_var2 = 0;
  var_18 = (s32*) (((u8 *) arg0) + 0);
  func_00252CF0(temp_16, 1);
  temp_2 = func_00252D10(temp_16, *((s32 *) (((u8 *) arg0) + new_var2)));
  func_00252D28(temp_16, *((s32 *) var_18), *((s32 *) (((u8 *) temp_2) + 0x14)), arg2, *((s32 *) (((u8 *) temp_2) + 0x18)));
}
