#include "common.h"

s32 *func_00403410();                            /* extern */
s32 func_003FE070();             /* static */
void func_003FEAF0();             /* static */
s32 func_00403808();                        /* static */
extern s32 (*D_0072C610)(void *, s32, s32, s32);

void func_003F8388(unsigned int arg0, s32 arg1)
{
  s32 sp[0x30];
  s32 *new_var2;
  s32 i;
  int new_var3;
  int new_var;
  if (func_00403808(arg0) != 0)
  {
    i = 1;
    new_var = func_003FE070(sp, *((s32 *) (((s8 *) func_00403410(arg0)) + 4))) - i;
    for (i = new_var; i >= 0; i--)
    {
      new_var2 = sp;
 do { do { } while (new_var3 = 0); } while (0);
      func_003FEAF0(new_var2[i], arg1);
    }

  }
}
