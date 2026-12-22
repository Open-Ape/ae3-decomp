#include "common.h"

void **func_0020B468(void *);                       /* extern */
s32 func_0020B470(s32);                             /* extern */

s32 func_00357100(void *arg0)
{
  s32 temp_s0;
  s32 var_s1;
  s32 var_s3;
  s32 var_v0;
  var_v0 = 0;
  if ((*((s32 *) (((s8 *) arg0) + 0xC))) > 0)
  {
    var_s1 = 0;
    var_s3 = 0;
 dummy_label_110683: ;
    do
    {
      temp_s0 = var_s1 * 8;
      var_s1 += 1;
      if (func_0020B470((*((s32 *) (((s8 *) arg0) + 0x18))) + temp_s0) != 0)
      {
        var_s3 += ((u32) (*((u32 *) (((s8 *) func_0020B468((*((s32 *) (((s8 *) arg0) + 0x18))) + temp_s0)) + 0x4C)))) < 2U;
      }
    }
    while (var_s1 < (*((s32 *) (((s8 *) arg0) + 0xC))));
    var_v0 = var_s3;
  }
  return var_v0;
}
