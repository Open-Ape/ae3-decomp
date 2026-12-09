#include "common.h"

extern "C" unsigned int _Znwj__00336254(s32) __asm__("_Znwj");
extern "C" void func_0059C400(s32, s32, s32, s32, s32, s32, s32, s32);

extern "C" s32 func_00336254(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
  s32 new_var3;
  s32 new_var2;
  unsigned int new_var;
  s32 temp_2;
  temp_2 = _Znwj__00336254(0x210);
  new_var = arg5;
  new_var3 = temp_2;
  func_0059C400(new_var3, arg0, arg1, arg2, arg3, new_var2 = arg4, new_var, arg6);
  return new_var3;
}
