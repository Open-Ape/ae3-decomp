#include "common.h"

extern "C" s32 memmove(s32, s32, s32);
extern "C" s32 EntityStates_deleteAll(s32, s32, s32);

/* Deletes the states that were left since the last time; runs at the end of each update and before the machine is
 * destroyed. */
extern "C" void EntityStateMachine_deleteOldStates(u8 **arg0) {
  s32 temp_16;
  s32 new_var;
  s32 temp_18;
  u8 *temp_15;
  u8 *temp_17;
  temp_18 = 8;
  temp_15 = *arg0;
  new_var = *((s32 *) (((u8 *) temp_15) + temp_18));
  EntityStates_deleteAll(new_var, *((s32 *) (((u8 *) temp_15) + 0xC)), 0);
  temp_17 = *arg0;
  temp_18 = *((s32 *) (((u8 *) temp_17) + 8));
  temp_16 = *((s32 *) (((u8 *) temp_17) + 0xC));
  memmove(temp_18, temp_16, 0);
  *((s32 *) (((u8 *) temp_17) + 0xC)) = (s32) ((*((s32 *) (((u8 *) temp_17) + 0xC))) - ((((s32) (temp_16 - temp_18)) >> 2) * 4));
}
