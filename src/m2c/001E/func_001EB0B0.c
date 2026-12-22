#include "common.h"

s32 func_001EB0B0(void *arg0)
{
  s8 *new_var;
  int new_var2;
  new_var2 = 0x80;
#ifdef VERSION_SCPS_15096
  new_var = ((s8 *) arg0) + 0x24;
  return ((*((s32 *) (((s8 *) arg0) + 0x20))) + new_var2) + ((*((s32 *) (((s8 *) (*((void **) new_var))) + 0x48))) * 8);
#else
  new_var = ((s8 *) arg0) + 0x28;
  return ((*((s32 *) (((s8 *) arg0) + 0x24))) + new_var2) + ((*((s32 *) (((s8 *) (*((void **) new_var))) + 0x48))) * 8);
#endif
}
