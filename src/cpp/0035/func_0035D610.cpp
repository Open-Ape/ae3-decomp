#include "common.h"

extern "C" volatile int func_0035CFCC__0035D610(...) __asm__("func_0035CFCC");
extern "C" s32 func_004014F8(s32, s32, s32, s32);

extern "C" void func_0035D610(u8 *arg0, s32 arg1) {
  u8 **new_var;
  int new_var2;
  new_var = (u8 **) (((u8 *) arg0) + 0x14);
  func_0035CFCC__0035D610();
  new_var2 = *((s32 *) (((u8 *) (*new_var)) + 0xC));
  func_004014F8(new_var2, 8, arg1 + 0x40, 0);
}
