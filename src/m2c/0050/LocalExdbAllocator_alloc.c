#include "common.h"

/* Hands out the next piece of the fixed memory pool for settings tables by moving a mark; there is no check against
 * its end. */
s32 LocalExdbAllocator_alloc(void *arg0, s32 arg1)
{
  s32 temp_t7;
  s8 *new_var;
  s32 new_var2;
  new_var2 = *((s32 *) (new_var = ((s8 *) arg0) + 4));
  temp_t7 = *((s32 *) (((s8 *) arg0) + 8));
  *((s32 *) (((s8 *) arg0) + 8)) = (s32) (temp_t7 + arg1);
  return new_var2 + temp_t7;
}
