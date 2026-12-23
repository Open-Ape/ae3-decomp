#include "common.h"

s32 sceMpegResetDefaultPtsGap(void *arg0)
{
  void *temp_v1;
  s8 *new_var;
  int new_var2;
  temp_v1 = *((void **) (((s8 *) arg0) + 0x40));
  new_var = (s8 *) temp_v1;
  *((s32 *) (new_var + 0x8C)) = (new_var2 = 0);
  *((s64 *) (new_var + 0x90)) = new_var2;
  return 1;
}
