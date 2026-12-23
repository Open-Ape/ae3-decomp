#include "common.h"

void func_0050B8A8(void *arg0, void *arg1)
{
  s32 *to = arg0;
  s32 *from = arg1;
  s32 first = from[0];
  s32 last = from[3];

  to[0] = first;
  to[3] = last;
  to[1] = from[1];
  to[2] = from[2];
}
