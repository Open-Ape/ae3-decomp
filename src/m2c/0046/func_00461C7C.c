#include "common.h"
#include "m2c_macros.h"

void func_00104470(void *, s32);
void func_0010CD14(void **);
void func_0010CD64(void *, f32);
void func_0010CD9C(void *);

void func_00461C7C(void *arg0)
{
  s32 state;
  void *first;
  void *second;
  void *third;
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
      first = arg0 + 0x140;
      second = arg0 + 0x220;
      third = arg0 + 0x300;
      func_0010CD9C(first);
      func_0010CD9C(second);
      func_0010CD9C(third);
      M2C_FIELD(arg0, f32 *, 0x128) = 2.0f;
      func_00104470(arg0, 1);
      func_0010CD14(first);
      func_0010CD14(second);
      func_0010CD64(third, 1.0f);
      M2C_FIELD(arg0, f32 *, 0x6C) = 1.0f;
      break;

    case 1:
      M2C_FIELD(arg0, f32 *, 0x124) = (f32) (M2C_FIELD(arg0, f32 *, 0x124) + ((M2C_FIELD(arg0, f32 *, 0x120)) * 500.0f));
      break;
  }
}
