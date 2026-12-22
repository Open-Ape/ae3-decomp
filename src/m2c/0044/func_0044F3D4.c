#include "common.h"

extern s32 D_00630284;

void func_0044F3D4(void)
{
  s32 temp_t7;
  temp_t7 = D_00630284 + 1;
  temp_t7 = (temp_t7 >= 7) ? (6) : (temp_t7);
  D_00630284 = temp_t7;
}
