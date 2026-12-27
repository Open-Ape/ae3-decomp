#include "common.h"

/* Resets the point index, disables node commands and discards any saved cursor when the curve starts. */
void SkyGeneratorPathSource_start(void *arg0)
{
  if (!arg0)
  {
  }
  *((s8 *) (((s8 *) arg0) + 0x10)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = -1;
}
