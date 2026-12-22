#include "common.h"

#ifdef VERSION_SCPS_15096
s32 func_001DFC3C(s32 arg0)
{
    u32 code = arg0 & 0xFFFF;
    if (code == 0xFF5E)
        return 0x301C;
    if (code == 0xD7)
        return 0xFF38;
    if (code == 0x20)
        return 0x20;
    if (code < 0xFF) {
        code |= 0xFF00;
        code = (u16)(code - 0x20);
    }
    return code;
}
#else
s32 func_001DFC3C(s32 arg0)
{
  s32 temp_a0;
  int new_var;
  s32 var_v0;
  temp_a0 = arg0 & 0xFFFF;
  var_v0 = 0x301C;
  if (temp_a0 != 0xFF5E)
  {
    new_var = 0x20;
    var_v0 = 0xFF38;
    if (temp_a0 != 0xD7)
    {
      var_v0 = ((temp_a0 ^ new_var) != 0) ? (temp_a0) : (0x20);
    }
  }
  return var_v0;
}
#endif
