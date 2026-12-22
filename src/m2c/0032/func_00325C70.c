#include "common.h"
#include "m2c_macros.h"

s32 func_00325D38(void *);                          /* extern */
s32 func_00325D40(void *);                          /* extern */
s32 func_00351218(void *);                          /* extern */
s32 func_00353D00(void *);                          /* extern */
extern M2C_UNK D_00709CA8;

s32 func_00325C70(void *arg0)
{
  s32 temp_v0;
  int new_var;
  s32 temp_v0_2;
  s32 var_t6;
  s32 var_v0;
  new_var = 4;
  if ((*((s32 *) (((s8 *) arg0) + 0x24))) != 0)
  {
    var_t6 = 0;
    if ((*((u8 *) (((s8 *) arg0) + 0x2A))) != 0)
    {
      goto block_2;
    }
    return var_t6;
  }
  block_2:
  if ((*((s32 *) (((s8 *) arg0) + 0x160))) == 2)
  {
    var_v0 = func_00325D40(arg0);
  }
  else
  {
    var_v0 = func_00325D38(arg0);
  }

  var_t6 = var_v0;
  if (var_v0 == 0)
  {
    temp_v0 = (*((s32 (**)(void *)) (((s8 *) (*((void **) (((s8 *) arg0) + 0)))) + 0x18)))(arg0);
    var_t6 = temp_v0;
    if (temp_v0 == 0)
    {
      temp_v0_2 = func_00353D00(arg0 + 0x40);
      var_t6 = temp_v0_2;
      if (temp_v0_2 == 0)
      {
        var_t6 = 0;
        if ((*((u8 *) (((s8 *) arg0) + 0xB1))) != 0)
        {
          temp_v0_2 = (s32) (*((s32 *) (((s8 *) (&D_00709CA8)) + new_var)));
          *((s32 *) (((s8 *) arg0) + 0x2C)) = (s32) (*((s32 *) (((s8 *) (&D_00709CA8)) + 0)));
          *((s32 *) (((s8 *) arg0) + 0x30)) = temp_v0_2;
          return func_00351218(arg0);
        }
        return var_t6;
      }
      return var_t6;
    }
    return var_t6;
  }
  return var_t6;
}
