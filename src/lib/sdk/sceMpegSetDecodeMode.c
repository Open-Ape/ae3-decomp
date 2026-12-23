#include "common.h"

void sceMpegSetDecodeMode(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
  void *temp_v0;
  temp_v0 = *((void **) (0x40 + ((s8 *) arg0)));
  *((s32 *) (((s8 *) temp_v0) + 0xB0)) = arg3;
 do { } while (0);
  *((s32 *) (((s8 *) temp_v0) + 0xA8)) = arg1;
  *((s32 *) (((s8 *) temp_v0) + 0xAC)) = arg2;
}
