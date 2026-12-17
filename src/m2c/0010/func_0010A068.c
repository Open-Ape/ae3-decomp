#include "common.h"
#include "m2c_macros.h"
void func_0020B0E4(s32);
void func_0020B114(void);
int func_00221644(void);
void func_002ABCA0(void *, f32, f32);
void func_002B8354(void *, f32, f32);
extern void *D_006A3318;
extern void *D_006A331C;
extern s128 D_006B9850;

u8 func_0010A068(void *arg0)
{
  u8 flag;
  s32 (***temp_v0_2)(void *);
  void **temp_v0;
  void *var_s0;
  var_s0 = arg0;
  /* matching device: keep the original object pointer for the second flag read. */
  __asm__("" : "+r"(var_s0));
  flag = *((u8 *) (((s8 *) var_s0) + 0x65));
  /* matching device: retain the object across the flag test. */
  asm volatile("" : : "r"(var_s0));
  if (flag == 0)
  {
    func_0020B0E4(-1);
    func_0020B114();
    temp_v0 = (void **)func_00221644();
    temp_v0_2 = (*((s32 (***(**)(void **, s128))(void *)) (((s8 *) (*temp_v0)) + 8)))(temp_v0, D_006B9850);
    if ((*(*temp_v0_2))(temp_v0_2) != 0x29)
    {
      f32 amount = 1.0f;
      f32 rate = 0.08f;
      func_002ABCA0(D_006A3318, 1.0f, rate);
      func_002B8354(D_006A331C, amount, rate);
    }
    else
    {
      f32 rate = 0.08f;
      func_002ABCA0(D_006A3318, 1.0f, rate);
      func_002B8354(D_006A331C, 0.5f, rate);
    }
  }
  return *((u8 *) (((s8 *) var_s0) + 0x65));
}
