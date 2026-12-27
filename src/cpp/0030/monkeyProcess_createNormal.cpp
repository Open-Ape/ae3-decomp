#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void monkey_NormalProcess_construct(s32, s32, s32, s32, s32, s32);

extern "C" s32 monkeyProcess_createNormal(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
  s32 temp_2;
  s32 new_var;
  new_var = 0xA0;
  temp_2 = _Znwj(new_var);
  new_var = arg0;
  monkey_NormalProcess_construct(temp_2, new_var, arg1, arg2, arg3, arg4);
  return temp_2;
}
