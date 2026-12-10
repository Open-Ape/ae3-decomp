#include "common.h"

extern "C" void func_0027E710(s32, s32, s32, s32, s32, s32, s32, s32);
extern "C" s32 func_0027EEBC(s32, s32);
extern "C" s32 _Znwj(s32);

extern "C" void func_0028165C(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
  s32 temp_2;
  temp_2 = _Znwj(0xB0);
  func_0027E710(temp_2, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
  func_0027EEBC(*((s32 *) (((u8 *) arg0) + 0x50)), temp_2);
}
