#include "common.h"

extern void *D_006496D8;

void func_00266F88(s32 arg0)
{
  int new_var2;
  s8 *new_var;
  if (D_006496D8 != 0)
  {
    new_var2 = arg0 & 0xFF;
    new_var = (s8 *) (((s8 *) D_006496D8) + 0x3C);
    *new_var = (s8) new_var2;
  }
}
