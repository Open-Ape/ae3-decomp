#include "common.h"

void func_001ED344(void *arg0)
{
  int new_var;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0x3E8;
  *((s32 *) (((s8 *) arg0) + 4)) = (new_var = 0);
 do { *((s32 *) (((s8 *) arg0) + new_var)) = 0; *((s32 *) (((s8 *) arg0) + 0xC)) = 0; } while (new_var);
  *((s32 *) (((s8 *) arg0) + 8)) = new_var;
}
