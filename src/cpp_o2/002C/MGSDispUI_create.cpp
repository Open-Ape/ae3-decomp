#include "common.h"

extern s32 MGSDispUI_delete;
extern "C" u8 *_Znwj__002C36B0(s32) __asm__("_Znwj");
extern s32 MGSDispUI_update;
extern "C" s32 MGSDispUI_loadLayout(void *, s32, s32, s32, f32, f32, f32);
extern "C" s32 mgsTasks_add(s32, u8 *, s32, s32 *, s32 *);
extern "C" s32 memset(u8 *, s32, s32);

/* Makes a task that shows one picture of a layout for some seconds; without the layout the task ends at once. */
extern "C" u8 *MGSDispUI_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0, f32 fparg1, f32 fparg2, f32 fparg3) {
  u8 *temp_2;
  u8 *var_14;
  temp_2 = _Znwj__002C36B0(0x3C);
  memset(temp_2, 0, 0x3C);
  mgsTasks_add(arg0, temp_2, 0, &MGSDispUI_update, &MGSDispUI_delete);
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
    if (MGSDispUI_loadLayout(temp_2, arg1, arg2, arg3, fparg0, fparg1, fparg2) < 0)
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
