#include "common.h"

extern s32 D_006DB428;
extern u8 D_0072BFB4;
extern "C" s32 _ZSt20__throw_out_of_rangePKc(...);

extern "C" u8 *func_001DE018(u8 **arg0, u32 arg1) {
  u8 **new_var;
  u8 **temp_13;
  u8 *temp_16;
  u8 *temp_15;
  temp_16 = *arg0;
  if (arg1 >= ((u32) (((s32) ((*((s32 *) (((u8 *) temp_16) + 4))) - (*((s32 *) (((u8 *) temp_16) + 0))))) >> 2)))
  {
    _ZSt20__throw_out_of_rangePKc(&D_006DB428);
  }
  new_var = &temp_16;
  temp_13 = ( u8**) ((*((s32 *) (((u8 *) (*new_var)) + 0))) + (arg1 * 4));
  temp_15 = *temp_13;
  *(temp_15 + (*((s32 *) (((u8 *) temp_15) + (-0xC))))) = D_0072BFB4;
  return *temp_13;
}
