#include "common.h"

extern void *D_00693D28;

void func_002EA66C(s32 arg0)
{
  int new_var;
  if (D_00693D28 != 0)
  {
    new_var = arg0 & 0xFF;
#ifdef VERSION_SCPS_15096
    *((s8 *) (((s8 *) D_00693D28) + 0x753)) = (s8) new_var;
#else
    *((s8 *) (((s8 *) D_00693D28) + 0x757)) = (s8) new_var;
#endif
  }
}
