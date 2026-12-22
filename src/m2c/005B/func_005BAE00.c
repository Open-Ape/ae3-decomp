#include "common.h"

void func_005BAE00(void *arg0, int arg1)
{
  *((s8 *) (((s8 *) arg0) + 0x14)) = arg1;
  *((s8 *) (((s8 *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x18)))) + 0x46C)))) + 8)) = 1;
}
