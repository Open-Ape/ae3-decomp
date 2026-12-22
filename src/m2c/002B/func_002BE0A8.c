#include "common.h"

extern void *D_006931D0;

void func_002BE0A8(void)
{
  s8 *new_var;
  new_var = (s8 *) D_006931D0;
  *((s8 *) (new_var + 0x10)) = 0;
  *((s32 *) (new_var + 0xC)) = 2;
}
