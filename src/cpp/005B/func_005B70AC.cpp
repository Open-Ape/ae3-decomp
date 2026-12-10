#include "common.h"

extern s32 D_00697D4C;
extern u8 D_0072BFB4;
extern "C" s32 func_0035AC54(s32);
extern "C" s32 func_0035B79C(s32, void *);
extern "C" s32 func_0035B8C4(s32, void *, s32, s32, s32, s32);

extern "C" void func_005B70AC(u8 *arg0, s32 arg1, s32 arg2) {
  s32 temp_2;
  s32 temp_2_2;
  u8 *temp_14;
  u8 *temp_15;
  u8 *new_var;
  if ((*((u8 *) (((u8 *) arg0) + 0x10))) == 0)
  {
    temp_14 = *((u8 **) (((u8 *) arg0) + 0));
    *(temp_14 + (*((s32 *) (((u8 *) temp_14) + (-0xC))))) = D_0072BFB4;
    new_var = *((u8 **) (((u8 *) arg0) + 0));
    func_0035B8C4(D_00697D4C, new_var, *((s32 *) (((u8 *) arg0) + 8)), *((s32 *) (((u8 *) arg0) + 0xC)), arg1 & 0xFF, arg2 & 0xFF);
    temp_15 = *((u8 **) (((u8 *) arg0) + 0));
    *(temp_15 + (*((s32 *) (((u8 *) temp_15) + (-0xC))))) = D_0072BFB4;
    temp_2 = func_0035B79C(D_00697D4C, *((u8 **) (((u8 *) arg0) + 0)));
    if (temp_2 != 0)
    {
      temp_2_2 = func_0035AC54(temp_2);
      if (temp_2_2 != 0)
      {
        *((s32 *) (((u8 *) arg0) + 4)) = temp_2_2;
        *((u8 *) (((u8 *) arg0) + 0x10)) = 1U;
      }
    }
  }
}
