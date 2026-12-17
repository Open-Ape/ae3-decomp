#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104434(void *, s32);
void func_00104470(void *, s32);
f32 func_001062DC(s128);
s128 func_001063BC(s128);
s128 func_0010694C(s128, s128, f32);
void func_0010CD9C(void *);
void func_0010EFE0(u8 *, const char *);
s32 func_0047439C();
extern const char D_006BE5B0;
extern const char D_006BE610;

void func_00473A7C(void *arg0)
{
  /* matching device: share the argument in a1 across all three exits to the state setter. */
  register s32 next asm("a1");
  u32 mode;
  mode = -1U;
  if (((M2C_FIELD(arg0, u8 *, 0x78)) == 0) && (!((M2C_FIELD(arg0, f32 *, 0x6C)) > 0.0f)))
  {
    mode = M2C_FIELD(arg0, u32 *, 0x60);
  }
  switch (mode)
  {
    case 0:
      func_0010EFE0(M2C_FIELD(arg0, u8 **, 0xE0), &D_006BE5B0);
      M2C_FIELD(arg0, _Bool *, 0x13A4) = 0;
      M2C_FIELD(arg0, _Bool *, 0x13A6) = 1;
      M2C_FIELD(arg0, _Bool *, 0x13A5) = 0;
      M2C_FIELD(arg0, _Bool *, 0x13A7) = 0;
      M2C_FIELD(arg0, f32 *, 0x13A8) = 0.0f;
      M2C_FIELD(arg0, f32 *, 0x13AC) = 0.0f;
      M2C_FIELD(arg0, s32 *, 0x13B0) = 0;
      func_00104470(arg0, 1);
      func_0010CD9C((M2C_FIELD(arg0, u8 **, 0x5F0)) + 0x540);
      func_0010CD9C((M2C_FIELD(arg0, u8 **, 0x5F0)) + 0x620);
      return;

    case 1:
      M2C_FIELD(arg0, f32 *, 0x13AC) = (f32) ((M2C_FIELD(arg0, f32 *, 0x13AC)) + (M2C_FIELD(arg0, f32 *, 0x120)));
      M2C_FIELD(arg0, s128 *, 0x100) = func_0010694C(M2C_FIELD(arg0, s128 *, 0x100), func_001063BC(M2C_FIELD(arg0, s128 *, 0xF0)), 0.2f);
      if ((M2C_FIELD(arg0, f32 *, 0x13AC)) >= (M2C_FIELD(arg0, f32 *, 0x558))) {
        func_00104434(arg0, 4);
        return;
      }
      if ((M2C_FIELD(arg0, f32 *, 0x13A8)) >= (M2C_FIELD(arg0, f32 *, 0x554))) {
        func_00104434(arg0, 2);
        M2C_FIELD(arg0, _Bool *, 0x13A7) = 1;
      }
      return;

    case 5: return;
    default:
      return;

    case 2:
      func_0010EFE0(M2C_FIELD(arg0, u8 **, 0xE0), &D_006BE610);
      func_00104470(arg0, 1);
      M2C_FIELD(arg0, s32 *, 0x74) = 0;
      M2C_FIELD(arg0, _Bool *, 0x78) = 1U;
      break;

    case 3:
      M2C_FIELD(arg0, _Bool *, 0x13A6) = 0;
      next = func_0047439C(arg0, 0);
      func_001043E8(arg0, next, 1);
      return;

    case 4:
      M2C_FIELD(arg0, _Bool *, 0x13A6) = 0;
      if (func_001062DC(M2C_FIELD(arg0, s128 *, 0xF0)) < 40.0f) {
        next = 12;
        func_001043E8(arg0, next, 1);
        return;
      }
      next = 3;
      func_001043E8(arg0, next, 1);
      return;
  }
}
