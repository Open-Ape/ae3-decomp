#include "common.h"
#include "m2c_macros.h"
void func_00277118(s32, M2C_UNK, f32);
void func_004E4210(s32, void *, M2C_UNK, M2C_UNK, f32);
void func_00572AE0(void *);
void func_00572C0C(void *, f32, f32);
void func_00572CD8(void *, f32, f32);
extern f32 D_00635488;
static inline f32 inline_fn(void *arg0)
{
  return *((f32 *) (((s8 *) arg0) + 0x24));
}

s32 func_00315DF0(void **arg0)
{
  f32 temp_f20;
  s32 temp_t4;
  s32 temp_t5;
  s32 temp_t7;
  s32 var_v0;
  s32 var_v0_2;
  void **temp_a0;
  void *temp_s0;
  void *temp_s1;
  temp_s0 = *arg0;
  if (temp_s0 != 0)
  {
    temp_f20 = *((f32 *) (((s8 *) temp_s0) + 0xC));
    *((f32 *) (((s8 *) temp_s0) + 0xC)) = (f32) (temp_f20 + D_00635488);
    func_00572AE0(temp_s0);
    temp_t7 = *((s32 *) (((s8 *) temp_s0) + 0x10));
    temp_t4 = temp_t7 + 1;
    temp_t5 = *(*((s32 **) (((s8 *) temp_s0) + 4)));
    /* matching device: keep the current and next indices distinct. */
    asm("" : "+&r"(temp_t7));
    u8 *current = (u8 *)temp_t5 + temp_t7 * 48;
    temp_s1 = ((u8 *) temp_t5) + (temp_t4 * 0x30);
    if ((*((f32 *) (((s8 *) current) + 0x28))) < (*((f32 *) (((s8 *) temp_s0) + 0xC))))
    {
      *((s32 *) (((s8 *) temp_s0) + 0x10)) = temp_t4;
      func_004E4210(*((s32 *) (((s8 *) temp_s0) + 8)), temp_s1, 0, 1, *((f32 *) (((s8 *) temp_s1) + 0x20)));
      func_00277118(*((s32 *) (((s8 *) temp_s0) + 8)), 0, inline_fn(temp_s1));
    }
    func_00572C0C(temp_s0, temp_f20, *((f32 *) (((s8 *) temp_s0) + 0xC)));
    func_00572CD8(temp_s0, temp_f20, *((f32 *) (((s8 *) temp_s0) + 0xC)));
    temp_a0 = *(*((void ****) (((s8 *) temp_s0) + 0)));

    var_v0_2 = (*((f32 (**)(void **)) (((s8 *) (*temp_a0)) + 0x18)))(temp_a0) <= (*((f32 *) (((s8 *) temp_s0) + 0xC)));
    var_v0 = var_v0_2 ^ 1;
  }
  else
  {
    var_v0 = 0;
  }
  return var_v0;
}
