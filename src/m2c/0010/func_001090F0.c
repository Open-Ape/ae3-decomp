#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00109344(void *);                      /* extern */
extern u8 D_006354E0;
extern u8 D_006354EA;

void func_001090F0(s32 *arg0)
{
  s32 var_s1;
  s32 var_t6;
  void *var_s0;
  var_t6 = 0;
  if (D_006354EA != 0)
  {
    var_t6 = D_006354E0 == 0;
  }
  if (var_t6 & 0xFF)
  {
    var_s1 = 0;
    if ((*arg0) > 0)
    {
      var_s0 = arg0;
      var_s0 = var_s0 + 0x10;
      do
      {
        var_s1 += 1;
        func_00109344(var_s0);
        var_s0 += 0x80;
      }
      while (var_s1 < (*arg0));
    }
  }
}
