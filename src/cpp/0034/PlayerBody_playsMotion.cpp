#include "common.h"

extern "C" u8 *PlayerBody_getMotion(s32);
extern "C" s32 strcmp(s32, s32);

extern "C" s32 PlayerBody_playsMotion(s32 arg0, s32 arg1, s32 arg2) {
  int new_var;
  new_var = (*((s32 *) (((u8 *) PlayerBody_getMotion(arg0)) + 8))) + (arg2 * 0x160);
  return strcmp((*((s32 *) (((u8 *) new_var) + 0x148))) + 9, arg1) == 0;
}
