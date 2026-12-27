#include "common.h"

/* Fills a date with time with values without a meaning; the real date is set afterwards. */
void FortuneDate_construct(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 3;
  *((s32 *) (((s8 *) arg0) + 8)) = 4;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 5;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 6;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 7;
}
