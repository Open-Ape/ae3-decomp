#include "common.h"

s128 func_00235940(void **, s128);
void func_0029023C(void *, s128, s128, s32, s32, s32);
int func_0032D214(void);
void func_005760C0(void *, s128, s128, void **, s128, s32);
extern s128 D_007082D0;

void func_0057667C(void *arg0, s128 arg1, s128 arg2)
{
  u8 sp[0x30] __attribute__((aligned(16)));
  s128 temp_s3;
  void **temp_v0;
  void *temp_s0;
  temp_v0 = (void **)func_0032D214();
  *((_Bool *) (((s8 *) arg0) + 0x44)) = 0;
  if (temp_v0 != 0)
  {
    temp_s0 = (*((void *(**)(void **, s128)) (((s8 *) (*temp_v0)) + 8)))(temp_v0, D_007082D0);
    temp_s3 = func_00235940(temp_v0, arg1);

    if ((*((f32 *) (((s8 *) temp_s0) + 4))) > 0.0f)
    {
      if ((*((s32 (**)(void *, s128)) (((s8 *) (*((void **) (((s8 *) temp_s0) + 0)))) + 4)))(temp_s0, arg1) & 0xFF)
      {
        func_0029023C(sp, arg1, temp_s3, 0, 3, 0);
        u8 hit = sp[0x2C];
        int miss = hit ^ 1;
        if (miss)
        {
          *((_Bool *) (((s8 *) arg0) + 0x44)) = 1;
        }
        else
        {
          goto block_6;
        }
      }
      else
      {
        goto block_6;
      }
    }
    else
    {
      block_6:
      func_005760C0(arg0, arg1, arg2, temp_v0, temp_s3, 5);

    }
  }
}
