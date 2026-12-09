#include "common.h"

extern u8 *D_006971D8;
extern s32 D_006B2B38;
extern "C" u8 *_Znwj(s32);
extern "C" s32 func_0035179C(void *, s32, s32, s32, void *, void *, f32);

extern "C" u8 *func_00333A2C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 fparg0, f32 fparg1) {
  u8 *new_var;
  u8 *temp_2;
  temp_2 = _Znwj(0x70);
  func_0035179C(temp_2, arg0, arg3, arg2, new_var = *((u8 **) (((u8 *) D_006971D8) + 0xC0)), *((u8 **) (((u8 *) D_006971D8) + 0xC4)), fparg0);
  *((s32 *) (((u8 *) temp_2) + 0x60)) = arg1;
  *((f32 *) (((u8 *) (*((u8 **) (((u8 *) D_006971D8) + 0xC0)))) + 0x10)) = fparg1;
  *((f32 *) (((u8 *) (*((u8 **) (((u8 *) D_006971D8) + 0xC4)))) + 0x10)) = fparg1;
  *((s32 **) (((u8 *) temp_2) + 0)) = &D_006B2B38;
  return temp_2;
}
