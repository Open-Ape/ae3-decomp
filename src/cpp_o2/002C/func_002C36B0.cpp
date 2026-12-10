#include "common.h"

extern s32 D_002C34F8;
extern "C" u8 *_Znwj__002C36B0(s32) __asm__("_Znwj");
extern s32 func_002C3384;
extern "C" s32 func_002C3568(void *, s32, s32, s32, f32, f32, f32);
extern "C" s32 func_002C5E84(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 func_0042B320(u8 *, s32, s32);

extern "C" u8 *func_002C36B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
  u8 *temp_2;
  u8 *var_14;
  temp_2 = _Znwj__002C36B0(0x3C);
  func_0042B320(temp_2, 0, 0x3C);
  func_002C5E84(arg0, temp_2, 0, &func_002C3384, &D_002C34F8);
  if (temp_2 != 0)
  {
    if (arg1)
    {
      *((s32 *) (((u8 *) temp_2) + 0x30)) = arg5;
      *((s32 *) (((u8 *) temp_2) + 0x34)) = arg4;
      *((s32 *) (((u8 *) temp_2) + 0x28)) = 0;
      *((f32 *) (((u8 *) temp_2) + 0x2C)) = fparg3;
      *((s32 *) (((u8 *) temp_2) + 0x38)) = 0;
    }
    else
    {
      *((s32 *) (((u8 *) temp_2) + 0x30)) = arg5;
      *((s32 *) (((u8 *) temp_2) + 0x34)) = arg4;
      *((s32 *) (((u8 *) temp_2) + 0x28)) = 0;
      *((f32 *) (((u8 *) temp_2) + 0x2C)) = fparg3;
      *((s32 *) (((u8 *) temp_2) + 0x38)) = 0;
    }
    if (func_002C3568(temp_2, arg1, arg2, arg3, fparg0, fparg1, fparg2) < 0)
    {
      var_14 = *((u8 **) (((u8 *) temp_2) + 8));
      *((s32 *) (((u8 *) temp_2) + 0x10)) = (s32) ((*((s32 *) (((u8 *) temp_2) + 0x10))) | 6);
      loop_3:
      if (var_14 != 0)
      {
        *((s32 *) (((u8 *) var_14) + 0x10)) = (s32) ((*((s32 *) (((u8 *) var_14) + 0x10))) | 6);
        var_14 = *((u8 **) (((u8 *) var_14) + 8));
        goto loop_3;
      }

    }
  }
  return temp_2;
}
