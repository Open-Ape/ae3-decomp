#include "common.h"

void func_0038EC34(void *, s32, f32, f32);
void func_0053E198(void *arg0)
{
  f32 *var_s0;
  f32 temp_f2;
  s32 var_s1;
  void *var_s2;
  if ((*((f32 *) (((s8 *) arg0) + 4))) <= (*((f32 *) (((s8 *) arg0) + 8))))
  {
    *((f32 *) (((s8 *) arg0) + 8)) = 0.0f;
  }
  else
  {
    *((f32 *) (((s8 *) arg0) + 8)) = (f32) ((*((f32 *) (((s8 *) arg0) + 8))) + 1.0f);
  }
  var_s2 = arg0;
  var_s1 = 0;
  do
  {
    if (var_s1 == 0)
    {
      if ((*((u8 *) (((s8 *) var_s2) + 0x48))) != 0)
      {
        func_0038EC34(*((void **) (((s8 *) var_s2) + 0)), *((s32 *) (((s8 *) var_s2) + 0x44)), *((f32 *) (((s8 *) var_s2) + 0xC)), 0.0f);
      }
    }
    var_s0 = (f32 *)(var_s1 * 4 + (s32)(var_s2 + 0xC));
    func_0038EC34(*((void **) (((s8 *) var_s2) + 0)), *((s32 *) (((s8 *) ((u32)var_s2 + (u32)(var_s1 << 2))) + 0x24)), *var_s0, 0.0f);
    temp_f2 = (f32) var_s1;
    var_s1 += 1;
    *var_s0 *= (temp_f2 * 0.006f) + 0.86f;
  }
  while (var_s1 < 6);
}
