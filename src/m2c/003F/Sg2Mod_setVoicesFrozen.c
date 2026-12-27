#include "common.h"

s32 *sh_getPointer();
s32 Sg2Slot_listOfOwner();
void Sg2Slot_setFrozen();
s32 sh_isValid();
extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Stops all voices of a player where they are by setting their pitch to 0, or lets them go on. */
void Sg2Mod_setVoicesFrozen(unsigned int arg0, s32 arg1)
{
  s32 sp[0x30];
  s32 *new_var2;
  s32 i;
  int new_var3;
  int new_var;
  if (sh_isValid(arg0) != 0)
  {
    i = 1;
    new_var = Sg2Slot_listOfOwner(sp, *((s32 *) (((s8 *) sh_getPointer(arg0)) + 4))) - i;
    for (i = new_var; i >= 0; i--)
    {
      new_var2 = sp;
 do { do { } while (new_var3 = 0); } while (0);
      Sg2Slot_setFrozen(new_var2[i], arg1);
    }

  }
}
