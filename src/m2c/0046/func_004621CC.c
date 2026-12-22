#include "common.h"

void func_004621CC(s32 arg0, s32 arg1, s32 tag)
{
  /* matching device: keep the original stack stores for the range iterator. */
  volatile int sp0;
  s32 temp_t7;
  s32 var_a0;
  var_a0 = arg0;
  sp0 = var_a0;
  if (var_a0 != arg1)
  {
 do { do { temp_t7 = var_a0 + 0x20; var_a0 = temp_t7; } while (temp_t7 != arg1); } while (0);
    sp0 = temp_t7;
  }
}
