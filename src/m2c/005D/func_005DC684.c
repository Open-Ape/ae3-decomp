#include "common.h"

void func_005DC684(void *arg0, int arg1)
{
  void *temp_t7;
  temp_t7 = *((void **) (((s8 *) arg0) + 4));
  *((s8 *) (((s8 *) temp_t7) + 0xAC)) = arg1;
  *((s32 *) (((s8 *) temp_t7) + 0xB0)) = 0;
}
