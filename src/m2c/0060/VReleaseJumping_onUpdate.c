#include "common.h"
#include "m2c_macros.h"
void * _Znwj(u32);
s32 EffectHandle_isAlive();
M2C_UNK **EffectHandle_placement();
M2C_UNK effects_playAt(void *, void *, s128);
void **getPlayer();
M2C_UNK Octaword_fromText();
void SoundEffect_setPitch();
M2C_UNK **sound_play();
M2C_UNK **SHandle_h2p();
s32 SHandle_isAlive();
M2C_UNK EntityState_construct_base();
void EntityState_changeTo();
void Timer_set(M2C_UNK **, f32);
f32 Timer_get();
void Timer_advance(M2C_UNK **, f32);
s32 PlayerGrip_isHolding();
void PlayerGrip_requestRelease();
s32 rope_isPlayerNotRunning();
s32 TrapConfig_getInteger();
s128 simd_Vector_make(f32, f32, f32, f32);
s128 RopeEntity_getPositionAt(s32, f32);
extern s32 D_00699A00;
extern M2C_UNK Rope_VWaitingForTouchState_vtable;
extern M2C_UNK D_0071C230;
extern s128 D_0071C360; /* "iRope" */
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
    if (rope_isPlayerNotRunning() != 0)
    {
      *((KeyCopy *) sp) = D_0071C550;
      temp_v0 = sound_play(sp);
      var_s0 = temp_v0;
      if (SHandle_isAlive(temp_v0) & 0xFF)
      {
        var_s0 = SHandle_h2p(var_s0);
        SoundEffect_setPitch(var_s0, TrapConfig_getInteger(D_00699A00, &D_0071C4E0));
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
  if (PlayerGrip_isHolding(var_s0) == 0)
  {
    var_s0 = (void *) (((u32) sp) + 0x20);
    Octaword_fromText(sp, &D_0071C570);
    new_var = *((s32 *) (((s8 *) var_s1) + 0x14));
    effects_playAt(var_s0, sp, RopeEntity_getPositionAt(new_var, *((f32 *) (((s8 *) var_s1) + 0x40))));
    if (EffectHandle_isAlive(var_s0) != 0)
    {
      var_s0 = EffectHandle_placement(var_s0);
      *((s128 *) (((s8 *) var_s0) + 0x40)) = simd_Vector_make(1.0f, 1.0f, 1.0f, 1.0f);
    }
    var_s0 = _Znwj(0x50);
    Octaword_fromText(sp, &D_0071C230);
    EntityState_construct_base(var_s0, sp);
    *((M2C_UNK **) (((s8 *) var_s0) + 0)) = &Rope_VWaitingForTouchState_vtable;
    Timer_set(var_s0 + 16, 0.0f);
    *((s8 *) (((s8 *) var_s0) + 0x44)) = 0;
    EntityState_changeTo(var_s1, var_s0);
  }
  else
    if (Timer_get(var_s2) > 0.07f)
  {
    PlayerGrip_requestRelease(var_s0);
  }
}
