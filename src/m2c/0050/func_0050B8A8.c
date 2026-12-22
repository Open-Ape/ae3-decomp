#include "common.h"

volatile unsigned int func_0050B8A8(void *arg0, void *arg1)
{
  s32 new_var2;
  s8 *new_var;
  new_var = (s8 *) arg0;
  if (1)
  {
    new_var2 = *((s32 *) (((s8 *) arg1) + 0xC));
    *((s32 *) (new_var + 0)) = (s32) (*((s32 *) (((s8 *) arg1) + 0)));
    *((s32 *) (new_var - -0xC)) = (s32) new_var2;
  }
  *((s32 *) (4 + new_var)) = (s32) (*((s32 *) (((s8 *) arg1) + 4)));
  *((s32 *) (new_var + 8)) = (s32) (*((s32 *) (((s8 *) arg1) + 8)));
}
