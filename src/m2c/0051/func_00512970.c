#include "common.h"

s32 func_00512970(void *arg0, f32 fparg0)
{
  s32 temp_t7;
  s32 var_v0;
  void *var_t6;
  var_t6 = *((void **) (((s8 *) arg0) + 4));
  var_v0 = *((s32 *) (((s8 *) var_t6) + 4));
  if (!(fparg0 < (*((f32 *) (((s8 *) var_t6) + 0)))))
  {
    temp_t7 = *((s32 *) (((s8 *) arg0) + 8));
    if (var_t6 != temp_t7)
    {
      loop_2:
      if (!(fparg0 <= (*((f32 *) (((s8 *) var_t6) + 0)))))
      {
        temp_t7 = *((s32 *) (((s8 *) arg0) + 8));
        var_v0 = *((s32 *) (((s8 *) var_t6) + 4));
        var_t6 += 8;
        if (var_t6 != temp_t7)
        {
          goto loop_2;
        }
      }

    }
  }
  return var_v0;
}
