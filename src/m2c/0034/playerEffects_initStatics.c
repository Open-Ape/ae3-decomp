#include "common.h"

extern s32 D_006975A0;
extern s32 D_00697640;

/* Clears the player voice and loop handles at startup. */
void playerEffects_initStatics(s32 arg0, s32 arg1)
{
  int new_var;
  s32 *var_t5;
  s32 var_t6;
  if (((arg1 ^ 0xFFFF) | (arg0 ^ 1)) == 0)
  {
    var_t6 = 1;
    D_006975A0 = 0;
    new_var = 4;
    var_t5 = &D_00697640;
    do
    {
      new_var = 1;
      *var_t5 = 0;
      var_t6 -= new_var;
      var_t5 += new_var;
    }
    while (var_t6 != (-1));
  }
}
