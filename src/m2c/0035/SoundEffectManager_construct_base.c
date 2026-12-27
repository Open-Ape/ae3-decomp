#include "common.h"
#include "m2c_macros.h"

s128 **operator_new(M2C_UNK);

/* Makes a manager without sounds and sets; the copy of the constructor for derived classes, never called. */
void SoundEffectManager_construct_base(s128 ***arg0)
{
  u8 sp[0x20];
  s128 **temp_v0;
  temp_v0 = operator_new(0x20);
  *((s128 **) (((s8 *) temp_v0) + 0)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x18)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x1C)) = 0;
  *arg0 = temp_v0;
}
