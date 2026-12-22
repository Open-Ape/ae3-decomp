#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025B424(s32);                         /* extern */

s32 func_0025B980(void *arg0)
{
  s32 temp_t7_2;
  s32 var_v0;
  void *temp_t7;
  var_v0 = 0;
  temp_t7 = *((void **) (((s8 *) arg0) + 8));
  *((void **) (((s8 *) arg0) + 0x234)) = temp_t7;
  if (temp_t7 != 0)
  {
    var_v0 = 0;
    do
    {
      temp_t7_2 = *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x234)))) + 0xC));
      *((void **) (((s8 *) arg0) + 0x234)) = (void *) (*((void **) (((s8 *) (*((void **) (((s8 *) arg0) + 0x234)))) + 4)));
      if (temp_t7_2 != 0)
      {
        var_v0 += 1;
        func_0025B424(temp_t7_2);
      }
    }
    while ((*((void **) (((s8 *) arg0) + 0x234))) != 0);
    var_v0 = var_v0;
  }
  *((void **) (((s8 *) arg0) + 0x234)) = 0;
  return var_v0;
}
