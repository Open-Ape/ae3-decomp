#include "common.h"

extern "C" s32 _Znwj__0030CD1C(s32) __asm__("_Znwj");
extern "C" void func_0055CE3C(s32, s32, s32, s32, s32);

extern "C" s32 func_0030CD1C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
  s32 temp_2;
 do { temp_2 = _Znwj__0030CD1C(0x90); func_0055CE3C(temp_2, arg0, arg1, arg2, arg3); return temp_2; } while (0);
}
