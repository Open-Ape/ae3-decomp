#include "common.h"

/* Copy for derived classes of the constructor of a date with time; fills in values without a meaning. */
void FortuneDate_construct_base(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 3;
  *((s32 *) (((s8 *) arg0) + 8)) = 4;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 5;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 6;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 7;
}
