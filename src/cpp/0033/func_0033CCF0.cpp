#include "common.h"

extern "C" s32 _Znwj__0033CCF0(s32) __asm__("_Znwj");
extern "C" void func_005A3E70(s32, s32, f32);

extern "C" s32 func_0033CCF0(s32 arg0, f32 fparg0) {
  s32 new_var;
  s32 temp_2;
  f32 new_var2;
  s32 new_var3;
  new_var2 = fparg0;
  new_var = _Znwj__0033CCF0(0x60);
  new_var3 = new_var;
  temp_2 = new_var3;
  func_005A3E70(temp_2, arg0, new_var2);
  new_var = temp_2;
  return new_var;
}
