#include "common.h"

extern s32 D_00635480;

volatile unsigned short func_002538CC(void)
{
#ifdef VERSION_SCPS_15096
  return 0xB0;
#else
  int new_var2;
  long long new_var;
  int new_var3;
  int new_var4;
  new_var = 1;
  new_var2 = (new_var3 = D_00635480 ^ new_var) != 0;
  return new_var4 = (new_var2) ? (0xB0) : (0x80);
#endif
}
