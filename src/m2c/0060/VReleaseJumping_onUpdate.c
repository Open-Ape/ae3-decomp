#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
s32 func_001651E4();
M2C_UNK **func_001652A8();
M2C_UNK func_00165578(void *, void *, s128);
void **getPlayer();
M2C_UNK Octaword_fromText();
void func_0035C44C();
M2C_UNK **func_00362178();
M2C_UNK **func_003704E8();
s32 func_0037052C();
M2C_UNK EntityState_construct_base();
void func_003781D0();
void Timer_set(M2C_UNK **, f32);
f32 Timer_get();
void Timer_advance(M2C_UNK **, f32);
s32 func_00381848();
void func_003818F0();
s32 func_00382718();
s32 func_00384444();
s128 func_0044BD3C(f32, f32, f32, f32);
s128 func_0060E57C(s32, f32);
extern s32 D_00699A00;
extern M2C_UNK VWaitingForTouchState_006B6B10_vtable;
extern M2C_UNK D_0071C230;
extern s128 D_0071C360;
extern M2C_UNK D_0071C4E0;
typedef struct { s128 a, b; } KeyCopy;
extern const KeyCopy D_0071C550;
extern M2C_UNK D_0071C570;

void VReleaseJumping_onUpdate(void *arg0)
{
  u8 sp[0x30] __attribute__((aligned(16)));
  s32 new_var;
  M2C_UNK **temp_v0;
  M2C_UNK **var_s0;
  M2C_UNK **var_s2;
  void **temp_v0_2;
  void *var_s1;
  var_s1 = arg0;
  var_s2 = arg0 + 0x44;
  Timer_advance(var_s2, 1.0f);
  if ((*((u8 *) (((s8 *) var_s1) + 0x48))) == 0)
  {
    if (func_00382718() != 0)
    {
      *((KeyCopy *) sp) = D_0071C550;
      temp_v0 = func_00362178(sp);
      var_s0 = temp_v0;
      if (func_0037052C(temp_v0) & 0xFF)
      {
        var_s0 = func_003704E8(var_s0);
        func_0035C44C(var_s0, func_00384444(D_00699A00, &D_0071C4E0));
      }
    }
    *((u8 *) (((s8 *) var_s1) + 0x48)) = 1U;
  }
  var_s0 = 0;
  temp_v0_2 = getPlayer();
  if (temp_v0_2 != 0)
  {
    var_s0 = (*((M2C_UNK **(**)(void **, s128)) (((s8 *) (*temp_v0_2)) + 8)))(temp_v0_2, D_0071C360);
  }
  if (func_00381848(var_s0) == 0)
  {
    var_s0 = (void *) (((u32) sp) + 0x20);
    Octaword_fromText(sp, &D_0071C570);
    new_var = *((s32 *) (((s8 *) var_s1) + 0x14));
    func_00165578(var_s0, sp, func_0060E57C(new_var, *((f32 *) (((s8 *) var_s1) + 0x40))));
    if (func_001651E4(var_s0) != 0)
    {
      var_s0 = func_001652A8(var_s0);
      *((s128 *) (((s8 *) var_s0) + 0x40)) = func_0044BD3C(1.0f, 1.0f, 1.0f, 1.0f);
    }
    var_s0 = _Znwj(0x50);
    Octaword_fromText(sp, &D_0071C230);
    EntityState_construct_base(var_s0, sp);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &VWaitingForTouchState_006B6B10_vtable;
    Timer_set(var_s0 + 16, 0.0f);
    *((s8 *) (((s8 *) var_s0) + 0x44)) = 0;
    func_003781D0(var_s1, var_s0);
  }
  else
    if (Timer_get(var_s2) > 0.07f)
  {
    func_003818F0(var_s0);
  }
}
