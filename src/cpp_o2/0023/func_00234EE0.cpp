#include "common.h"

extern "C" s32 _ZdlPv__00234EE0(void *) __asm__("_ZdlPv");
extern "C" s32 func_001015D0(s32);
extern "C" s32 func_004F202C(void *);
extern s32 D_00649090;

extern "C" void func_00234EE0(void) {
  s32 temp_14;
  s32 temp_4;
  u8 *temp_16;
  s32 var_15;
  temp_16 = (*(u8 * *)&D_00649090);
  if (temp_16 != 0)
  {
    func_004F202C(temp_16 + 0x410);
    temp_4 = *((s32 *) (((u8 *) temp_16) + 0));
    temp_14 = *((s32 *) (((u8 *) temp_16) + 4));
    if (temp_4 != temp_14)
    {
      var_15 = var_15 + 0x70;
      var_15 = temp_4;
      do
      {
        var_15 += 0x70;
      }
      while (var_15 != temp_14);
    }
    if (((((s32) ((*((s32 *) (((u8 *) temp_16) + 8))) - temp_4)) >> 4) * 0xB6DB6DB7) != 0)
    {
      func_001015D0(temp_4);
    }
    _ZdlPv__00234EE0(temp_16);
  }
  (*(u8 * *)&D_00649090) = 0;
}
