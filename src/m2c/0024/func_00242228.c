#include "common.h"

extern s8 D_006490E4;

s32 func_00242228(void *arg0, s32 arg1, u16 *arg2)
{
  s8 *new_var;
  new_var = (s8 *) ((*((s32 *) (((s8 *) (*((void **) (((s8 *) (((arg1 >> 0x10) * 0xC) + (*((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 0x18))))) + 8)))) + 0x2C))) + ((*arg2) * 0x10));
  if (!((*((u8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x18)))) + 9))) & (*((u8 *) (new_var + 0xC)))))
  {
    D_006490E4 = 1;
    return 0;
  }
  return 1;
}
