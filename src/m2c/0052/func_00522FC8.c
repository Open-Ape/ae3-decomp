#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00103310();                         /* extern */

typedef struct { void *vt; s32 a; s32 cnt; } SFC8;

void func_00522FC8(SFC8 *arg0)
{
  int new_var;
  s32 c = arg0->cnt;
  new_var = 0xFFFF;
  if (c < new_var)
  {
    arg0->cnt = c + 1;
    func_00103310(c + 1);
  }
}
