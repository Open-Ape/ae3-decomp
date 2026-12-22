#include "common.h"

void func_001DF020(s32 arg0, void *arg1)
{
  *((s32 *) (((s8 *) arg1) + 4)) = (*((s32 *) (((s8 *) arg1) + 0)) = 8);
  *((s32 *) (((s8 *) arg1) + 8)) = 0x148;
#ifdef VERSION_SCPS_15096
  *((s32 *) (((s8 *) arg1) + 0xC)) = 0x138;
#else
  *((s32 *) (((s8 *) arg1) + 0xC)) = 0x148;
#endif
}
