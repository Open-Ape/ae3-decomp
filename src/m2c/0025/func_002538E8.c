#include "common.h"

extern s32 D_00635480;

s32 func_002538E8(void)
{
#ifdef VERSION_SCPS_15096
  return 0x150;
#else
  s32 new_var;
  new_var = D_00635480;
  return (!((new_var ^ 1) != 0)) ? (0x180) : (0x150);
#endif
}
