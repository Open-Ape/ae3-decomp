#include "common.h"

extern "C" s32 *_Znwj(s32);
extern "C" s32 EntityStateMachine_construct(void *);

extern "C" void func_00378AEC(s32 **arg0, s32 arg1) {
  s32 *temp_2;
  temp_2 = _Znwj(0x40);
  EntityStateMachine_construct(temp_2);
  *arg0 = temp_2;
  *temp_2 = arg1;
}
