#include "common.h"

s32 *func_00403410();                            /* extern */
s32 func_003FE070();             /* static */
void func_003FE550();             /* static */
s32 func_00403808();                        /* static */
extern s32 (*D_0072C610)(void *, s32, s32, s32);

void func_003F8408(s32 arg0, s32 arg1)
{
  s32 sp[0x30];
  int new_var;
  s32 i;
  new_var = 0;
  if (func_00403808(arg0) != new_var)
  {
    for (i = func_003FE070(sp, *((s32 *) (((s8 *) func_00403410(arg0)) + 4))) - 1; i >= new_var; i--)
    {
 do { } while (new_var);
      func_003FE550(sp[i], arg1);
    }

  }
}
