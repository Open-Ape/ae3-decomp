#include "common.h"

extern "C" void func_0038DBF8(s32, f32, u8);

extern "C" void func_0038B164(s32 arg0, s32 arg1, f32 arg2) {
  s32 new_var3;
  u8 *temp_13;
  s32 *new_var2;
  u8 *new_var4;
  new_var3 = arg1;
  arg1 = new_var3;
  arg1 = arg0 + (arg1 << 5);
  temp_13 = (u8*) (arg1);
  new_var4 = ((u8 *) temp_13) + 4;
  if ((*((s32 *) new_var4)) != 5)
  {
    new_var2 = (s32 *) (((u8 *) temp_13) + 8);
    func_0038DBF8(*new_var2, arg2, 0);
  }
}
