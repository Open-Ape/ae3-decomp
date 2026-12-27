#include "common.h"

extern s32 game_buildKind;
extern s32 pads_states;

/* In builds other than kind 2, says whether L1, L2, R1 and R2 are all held; the start of the area then leaves out
 * items and script. */
s32 area_isSetupSkipHeld(void)
{
  unsigned long new_var;
  s32 var_v0;
  var_v0 = 0;
  new_var = 0x800;
  if ((((game_buildKind != 2) && (pads_states & 0x400)) && (pads_states & new_var)) && (pads_states & 0x2000))
  {
    var_v0 = 0;
    var_v0 = (pads_states & 0x4000) != var_v0;
  }
  return var_v0;
}
