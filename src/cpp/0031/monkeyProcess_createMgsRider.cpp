#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void monkey_MgsProcess_construct(s32, s32, s32, s32, s32);

extern "C" s32 monkeyProcess_createMgsRider(s32 arg0, s32 arg1, s32 arg2) {
  s32 temp_2;
  temp_2 = _Znwj(0xB0);
  monkey_MgsProcess_construct(temp_2, arg0, arg1, arg2, 2);
  return temp_2;
}
