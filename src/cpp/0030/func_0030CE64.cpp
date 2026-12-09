#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void func_0055E264(s32, s32, s32, s32, s32);

extern "C" s32 func_0030CE64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  s32 new_var;
  s32 temp_2;
  temp_2 = _Znwj(0xC0);
  new_var = arg3;
  func_0055E264(temp_2, arg0, arg1, arg2, new_var);
  return temp_2;
}
