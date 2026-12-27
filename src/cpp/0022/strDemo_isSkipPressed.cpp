#include "common.h"

extern s32 game_buildKind;
extern s32 pads_states;

/* Tells whether the player wants to skip a real-time demo with START; one kind of build asks for other buttons. */
extern "C" s32 strDemo_isSkipPressed(void) {
  s32 var_2;
  u8 *new_var;
  u8 **new_var2;
  new_var2 = &new_var;
  new_var = (u8 *) (&pads_states);
  if ((game_buildKind != 0) || (((var_2 = 1, ((*((s32 *) ((*new_var2) + 4))) & 0x40) == 0)) && ((var_2 = 0, ((*((s32 *) ((*new_var2) + 0))) & 0x400) != 0))))
  {
    var_2 = 0;
    var_2 = ((*((s32 *) ((*new_var2) + 4))) & 2) != var_2;
  }
  return var_2;
}
