#include "common.h"
#include "m2c_macros.h"

M2C_UNK Layout_setFlags(M2C_UNK **, M2C_UNK);
M2C_UNK Layout_setPictureFrame(M2C_UNK **, s32, f32);

/* Plays the opening of the bars at the upper and lower edge of the screen, one step per frame; returns 1 when it has
 * finished. */
s32 mgsSaveScreen_openBorder(M2C_UNK **arg0, void *arg1)
{
  s32 temp_t7;
  s32 var_s1;
  short new_var2;
  s32 var_s2;
  void *var_s0;
  int new_var3;
  s8 *new_var;
  var_s0 = arg1;
  var_s1 = 2;
  do
  {
    new_var = (s8 *) var_s0;
    new_var3 = 0x14;
    Layout_setPictureFrame(arg0, *((s32 *) (((s8 *) var_s0) + 0)), (f32) (*((s32 *) (new_var + 8))));
    new_var2 = 1;
    temp_t7 = *((s32 *) (((s8 *) var_s0) + 8));
    temp_t7 += new_var2;
    *((s32 *) (((s8 *) var_s0) + 8)) = temp_t7;
    if (!(temp_t7 <= new_var3))
    {
      *((s32 *) (((s8 *) var_s0) + 8)) = new_var3;
      var_s2 = 1;
    }
    else
    {
      var_s2 = 0;
    }
    var_s1 -= new_var2;
    var_s0 += 0x10;
  }
  while (var_s1 >= 0);
  Layout_setFlags(arg0, 8);
  return var_s2;
}
