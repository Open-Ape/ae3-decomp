#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void func_0055CDA8(s32, s32, s32, s32, s32);

extern "C" s32 func_0030CCA8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  s32 temp_2;
  temp_2 = _Znwj(0x20);
  func_0055CDA8(temp_2, arg0, arg1, arg2, arg3);
  return temp_2;
}
