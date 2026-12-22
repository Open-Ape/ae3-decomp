#include "common.h"
#include "m2c_macros.h"

s128 *func_0041B800(M2C_UNK);                       /* extern */
void func_0028F2B8(s128 *arg0, void *arg1);         /* static */
extern s128 *D_00691FC8;

void func_0028F0CC(void *arg0, s32 arg1, s32 arg2, f32 fparg0, f32 fparg1)
{
  s128 *temp_v0;
  u8 sp[0x10];
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  *((s32 *) (((s8 *) arg0) + 4)) = arg2;
  *((f32 *) (((s8 *) arg0) + 8)) = fparg0;
  *((f32 *) (((s8 *) arg0) + 0xC)) = fparg1;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  if (D_00691FC8 == 0)
  {
    temp_v0 = func_0041B800(0x18);
    *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
    D_00691FC8 = temp_v0;
  }
  func_0028F2B8(D_00691FC8, arg0);
}
