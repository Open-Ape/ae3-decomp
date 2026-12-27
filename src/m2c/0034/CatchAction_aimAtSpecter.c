#include "common.h"
#include "m2c_macros.h"
void screenGhost_start(f32, f32);
void screenGhost_setRandomScale(f32, f32);
void cameras_shake(f32, f32, f32, f32);
void PlayerEffects_playSound(void *, const char *);
s32 stage_isSpecter();
f32 fastSin(f32);
extern const char D_00712960[];

static inline s32 inline_fn(f32 arg0)
{
  return (s32) arg0;
}

/* Oscillates the camera distance between 40 and 80 units during a successful catch in a Specter area, adding timed
 * sounds and shakes. */
void CatchAction_aimAtSpecter(void *arg0, void *arg1)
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
  if (stage_isSpecter() != 0)
  {

    zero = 0.0f;
    new_var = (s8 *) var_s0;
    angle = 1.0f - ((*((f32 *) (new_var + 0xB8))) / (*((f32 *) (new_var + 0xB4))));
    angle *= 17.278759f;
    angle += 3.1415927f;
    temp_f0 = fastSin(angle);
    *((f32 *) (((s8 *) var_s1) + 0x224)) = zero;
    angle *= 0.21220659f;
    temp_f1 = inline_fn(angle);
    *((f32 *) (((s8 *) var_s1) + 0x220)) = (f32) ((temp_f0 * 20.0f) + 60.0f);
    if ((*((s32 *) (new_var + 0xBC))) != temp_f1)
    {
      *((s32 *) (new_var + 0xBC)) = temp_f1;
      PlayerEffects_playSound(*(u8 **)(new_var + 0x20) + 0x3D0, D_00712960);
      screenGhost_start(0.4f, 0.6f);
      screenGhost_setRandomScale(1.2f, 1.3f);
      cameras_shake(-0.4f, 2.0f, 0.35f, zero);
    }
  }
}
