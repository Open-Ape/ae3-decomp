#include "common.h"

/* Sets hour, minute and second of a date. */
void FortuneDate_setTime(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  *((s32 *) (0xC + ((s8 *) arg0))) = arg1;
  *((s32 *) (((s8 *) arg0) + 0x10)) = arg2;
  *((s32 *) (((s8 *) arg0) + 0x14)) = arg3;
}
