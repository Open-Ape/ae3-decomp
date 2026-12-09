#include "common.h"

extern "C" s32 *_Znwj(s32);
extern "C" s32 func_00378304(void *);

extern "C" void func_00378AEC(s32 **arg0, s32 arg1) {
  s32 *temp_2;
  temp_2 = _Znwj(0x40);
  func_00378304(temp_2);
  *arg0 = temp_2;
  *temp_2 = arg1;
}
