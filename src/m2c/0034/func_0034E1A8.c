#include "common.h"
#include "m2c_macros.h"
void func_00168838(f32, f32);
void func_00168888(f32, f32);
void func_0020C0F8(f32, f32, f32, f32);
void func_00349B2C(void *, const char *);
s32 func_0034ABE0();
f32 func_0036DA14(f32);
extern const char D_00712960[];

static inline s32 inline_fn(f32 arg0)
{
  return (s32) arg0;
}

void func_0034E1A8(void *arg0, void *arg1)
{
  f32 temp_f0;

  s32 temp_f1;
  s8 *new_var;
  f32 angle;
  f32 zero;
  void *var_s0;
  void *var_s1;
  var_s0 = arg0;
  var_s1 = arg1;
  if (func_0034ABE0() != 0)
  {

    zero = 0.0f;
    new_var = (s8 *) var_s0;
    angle = 1.0f - ((*((f32 *) (new_var + 0xB8))) / (*((f32 *) (new_var + 0xB4))));
    angle *= 17.278759f;
    angle += 3.1415927f;
    temp_f0 = func_0036DA14(angle);
    *((f32 *) (((s8 *) var_s1) + 0x224)) = zero;
    angle *= 0.21220659f;
    temp_f1 = inline_fn(angle);
    *((f32 *) (((s8 *) var_s1) + 0x220)) = (f32) ((temp_f0 * 20.0f) + 60.0f);
    if ((*((s32 *) (new_var + 0xBC))) != temp_f1)
    {
      *((s32 *) (new_var + 0xBC)) = temp_f1;
      func_00349B2C(*(u8 **)(new_var + 0x20) + 0x3D0, D_00712960);
      func_00168838(0.4f, 0.6f);
      func_00168888(1.2f, 1.3f);
      func_0020C0F8(-0.4f, 2.0f, 0.35f, zero);
    }
  }
}
