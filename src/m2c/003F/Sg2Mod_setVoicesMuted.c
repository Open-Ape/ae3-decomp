#include "common.h"

s32 *sh_getPointer();
s32 Sg2Slot_listOfOwner();
void Sg2Slot_setMuted();
s32 sh_isValid();
extern s32 (*D_0072C610)(void *, s32, s32, s32);

/* Silences all voices of a player or makes them audible again, probably without ending them. */
void Sg2Mod_setVoicesMuted(s32 arg0, s32 arg1)
{
  s32 sp[0x30];
  int new_var;
  s32 i;
  new_var = 0;
  if (sh_isValid(arg0) != new_var)
  {
    for (i = Sg2Slot_listOfOwner(sp, *((s32 *) (((s8 *) sh_getPointer(arg0)) + 4))) - 1; i >= new_var; i--)
    {
 do { } while (new_var);
      Sg2Slot_setMuted(sp[i], arg1);
    }

  }
}
