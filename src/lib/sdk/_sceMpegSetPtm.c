#include "common.h"

s32 _sceMpegSetPtm(void *arg0, s64 arg1)
{
  void *temp_a2;
  int new_var;
  temp_a2 = *((void **) (((s8 *) arg0) + 0x40));
  new_var = 0x108;
  *((s32 *) (((s8 *) temp_a2) + new_var)) = 1;
  *((s64 *) (((s8 *) temp_a2) + 0x100)) = arg1;
  *((s32 *) (((s8 *) temp_a2) + new_var)) = 1;
  return 1;
}
