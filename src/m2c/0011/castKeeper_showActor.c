#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_show(s32, s32, s32);
void (**filmSave_getInstance(M2C_UNK))();

/* Shows or hides an actor; the camera monkey is hidden while the player looks through its camera. */
void castKeeper_showActor(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_a2;
  s32 temp_t7;
  temp_a2 = arg2 & 0xFF;
  temp_t7 = *((s32 *) (((s8 *) ((arg1 * 0x10) + arg0)) + 0xC));
  if ((*((s32 *) (((s8 *) ((arg1 * 0x10) + arg0)) - -0xC))) != 0)
  {
    temp_t7 = (arg1 * 0x10) + arg0;
    Puppet_show(*((s32 *) (((s8 *) temp_t7) + 0xC)), temp_a2, temp_a2);
  }
}
