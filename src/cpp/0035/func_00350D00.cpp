#include "common.h"

extern s32 D_007131B0;
extern "C" s32 func_00350970__00350D00(...) __asm__("func_00350970");
extern "C" void func_00350C18(s32, void *, s32, s32, s32);

extern "C" s32 func_00350D00(s32 arg0, s32 arg1, s32 arg2) {
  s32 new_var;
  arg1 = arg1;
 do { } while (0);
  new_var = func_00350970__00350D00();
  func_00350C18(arg0, &D_007131B0, new_var, arg1, arg2);
  return arg0;
}
