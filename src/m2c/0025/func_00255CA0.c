#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0036D498();
M2C_UNK *func_0041B800();
extern M2C_UNK *D_00649680;

void func_00255CA0(void)
{
  u8 localArea[0x10];
  M2C_UNK *temp_v0;
  temp_v0 = func_0041B800(0x14);
  *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
  func_0036D498(((u8 *) temp_v0) + 4);
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
  D_00649680 = temp_v0;
}
