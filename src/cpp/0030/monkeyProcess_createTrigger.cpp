#include "common.h"

extern "C" s32 _Znwj(s32);
extern "C" void monkey_TriggerProcess_construct(s32, s32, s32, s32, s32);

extern "C" s32 monkeyProcess_createTrigger(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  s32 temp_2;
  temp_2 = _Znwj(0x20);
  monkey_TriggerProcess_construct(temp_2, arg0, arg1, arg2, arg3);
  return temp_2;
}
