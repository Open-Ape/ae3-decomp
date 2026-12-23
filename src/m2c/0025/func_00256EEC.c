#include "common.h"

void func_00256EEC(void *arg0, void *arg1)
{
  s32 first = *((s32 *) (((s8 *) arg1) + 0));
  s32 second = *((s32 *) (((s8 *) arg1) + 4));
  *((s32 *) (((s8 *) arg0) + 0xC)) = first;
  *((s32 *) (((s8 *) arg0) + 0x10)) = second;
}
