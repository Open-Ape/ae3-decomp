#include "common.h"

s32 func_003AF8F0(void *, void *, void *);
void func_003B76E8(s32, s32);
extern void *D_0064942C;

void func_00280328(s32 arg0, s32 arg1, u8 *arg2)
{
  s32 r;
  u8 *p = arg2 + 0x330;
  D_0064942C++;
  D_0064942C--;
  r = func_003AF8F0(D_0064942C, p, p);
  func_003B76E8(arg1, r);
}
