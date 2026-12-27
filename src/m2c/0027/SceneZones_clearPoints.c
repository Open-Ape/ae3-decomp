#include "common.h"
#include "m2c_macros.h"

s32 vector_moveDown_ZonePoint(s32, s32, s32, M2C_UNK);
M2C_UNK vector_destroyRange_ZonePoint(s32, s32, M2C_UNK);

/* Forgets all places around which zones are in use; each frame starts with this. */
void SceneZones_clearPoints(void **arg0)
{
  s32 temp_s0;
  s32 temp_s2;
  s32 new_var;
  void *temp_s1;
  temp_s1 = *arg0;
  temp_s0 = *((s32 *) (((s8 *) temp_s1) + 4));
  temp_s2 = *((s32 *) (((s8 *) temp_s1) + 0));
  vector_destroyRange_ZonePoint(vector_moveDown_ZonePoint(temp_s0, temp_s0, temp_s2, 0), new_var = *((s32 *) (((s8 *) temp_s1) + 4)), 0);
  *((s32 *) (((s8 *) temp_s1) + 4)) = (s32) ((*((s32 *) (((s8 *) temp_s1) + 4))) - ((((s32) (temp_s0 - temp_s2)) >> 4) * 0x10));
}
