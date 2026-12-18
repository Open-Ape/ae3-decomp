#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
s32 func_0036F508(void *, s32, s32);
extern M2C_UNK D_00698E48;

void func_004774FC(void *arg0)
{
  s32 state;
  state = -1;
  if (M2C_FIELD(arg0, u8 *, 0x78) == 0 && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f))
  {
    state = M2C_FIELD(arg0, s32 *, 0x60);
  }
  switch (state)
  {
    /* matching device: keep the upper bound in the state dispatch. */
    case 2: break;
    case 0:
      func_001043E8(M2C_FIELD(arg0, void **, 0x124), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x128), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x12C), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x130), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x134), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x138), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x13C), 3, 1);
      func_001043E8(M2C_FIELD(arg0, void **, 0x140), 3, 1);
      func_00104470(arg0, 1);
      M2C_FIELD(arg0, f32 *, 0x6C) = 0.5f;
      return;

    case 1:
      func_001043E8(arg0, func_0036F508(&D_00698E48, 0, 6) + 1, 1);
      return;
  }
}
