#include "common.h"

extern s32 D_0069A074;

void func_003A6AF0(void)
{
  s32 new_var2;
  s32 *new_var;
  if (D_0069A074 > 0)
  {
    new_var = &D_0069A074;
    new_var2 = *new_var;
    D_0069A074 -= 1;
    if (new_var2 >= 0x3D)
    {
      D_0069A074 = 0x3C;
    }
    return;
  }
  D_0069A074 = 0;
}
