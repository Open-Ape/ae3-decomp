#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void func_0055CCD4(s32, s32, s32, s32, s32, s32);

extern "C" s32 func_0030CC24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
  s32 temp_2;
  temp_2 = (unsigned long) _Znwj(0xA0);
  func_0055CCD4(temp_2, arg0, arg1, arg2, arg3, arg4);
  return temp_2;
}
