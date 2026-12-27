#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

M2C_UNK castKeeper_showActorFrame(void *, s32, s32);
extern s32 (***effects_host)(M2C_UNK);
extern s32 (*DebugMenuItem_vtable)(M2C_UNK **);
extern s32 (*DebugMenuItemTitle_vtable)(M2C_UNK **);
extern void *D_006A5AA4;
extern s32 (*DebugMenuItemBool_vtable)(M2C_UNK **);
extern s32 D_007307C4;
extern M2C_UNK D_007307D0;

/* Shows the other monkeys of the film as they are recorded for the current frame while one monkey is directed. */
void monkeyScreen_poseOthers(void)
{
  s32 temp_s1;
  s32 var_s0;
  var_s0 = 0;
  var_s0 = var_s0 * 4;
  temp_s1 = D_006A59F8->frame;
  do
  {
    if ((var_s0 != D_007307C4) & ((~(*(var_s0 + (&D_007307D0)))) != 0))
    {
      castKeeper_showActorFrame(D_006A5AA4, var_s0, temp_s1);
    }
    var_s0 += 1;
  }
  while (var_s0 < 4);
}
