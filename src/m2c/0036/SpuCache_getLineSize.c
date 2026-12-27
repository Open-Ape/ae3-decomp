#include "common.h"

/* Returns how many bytes the next step of the exchange moves: 30720, or fewer at the end. */
s32 SpuCache_getLineSize(void **arg0)
{
  s32 temp_t5;
  s32 temp_v0;
  void *temp_t7;
  s32 new_var;
  temp_t7 = *arg0;
  temp_t5 = *((s32 *) (((s8 *) temp_t7) + 8));
  new_var = *((s32 *) (((s8 *) temp_t7) + 0x24));
  temp_v0 = (*((s32 *) (((s8 *) temp_t7) + 0))) - new_var;
  return (temp_t5 < temp_v0) ? (temp_t5) : ((*((s32 *) (((s8 *) temp_t7) + 0))) - new_var);
}
