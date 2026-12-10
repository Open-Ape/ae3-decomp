#include "common.h"

extern "C" s32 func_0042B21C(s32, s32, s32);
extern "C" s32 func_005E4674(s32, s32, s32);

extern "C" void func_003786B0(u8 **arg0) {
  s32 temp_16;
  s32 new_var;
  s32 temp_18;
  u8 *temp_15;
  u8 *temp_17;
  temp_18 = 8;
  temp_15 = *arg0;
  new_var = *((s32 *) (((u8 *) temp_15) + temp_18));
  func_005E4674(new_var, *((s32 *) (((u8 *) temp_15) + 0xC)), 0);
  temp_17 = *arg0;
  temp_18 = *((s32 *) (((u8 *) temp_17) + 8));
  temp_16 = *((s32 *) (((u8 *) temp_17) + 0xC));
  func_0042B21C(temp_18, temp_16, 0);
  *((s32 *) (((u8 *) temp_17) + 0xC)) = (s32) ((*((s32 *) (((u8 *) temp_17) + 0xC))) - ((((s32) (temp_16 - temp_18)) >> 2) * 4));
}
