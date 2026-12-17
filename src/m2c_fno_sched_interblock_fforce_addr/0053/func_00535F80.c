#include "common.h"
#include "m2c_macros.h"

void func_0038F998(void *, int, f32, f32);

/* matching device: keep scheduling within each block and form addresses explicitly. */
void func_00535F80(void *self)
{
  f32 scaled;
  f32 value;
  f32 updated;
  s32 count;
  scaled = (M2C_FIELD(self, f32 *, 0x10)) * 1.25f;
  func_0038F998(M2C_FIELD(self, void **, 0), M2C_FIELD(self, s32 *, 8), scaled, scaled);
  value = M2C_FIELD(self, f32 *, 0x10);
  if (value > 1.0f)
  {
    /* matching device: reload the step in the descending branch. */
    __asm__ volatile("" : : : "memory");
    updated = value - (M2C_FIELD(self, f32 *, 0x14));
    store_value:
    M2C_FIELD(self, f32 *, 0x10) = updated;

  }
  else if (value < 1.0f)
  {
    updated = value + (M2C_FIELD(self, f32 *, 0x14));
    goto store_value;
  }
  count = M2C_FIELD(self, s32 *, 0x18);
  s32 old = count;
  M2C_FIELD(self, s32 *, 0x18) = ++count;
  M2C_FIELD(self, f32 *, 0x14) = (f32) ((M2C_FIELD(self, f32 *, 0x14)) * 0.86f);
  if (old >= 0x30)
  {
    M2C_FIELD(self, s32 *, 0x18) = 0;
    M2C_FIELD(self, f32 *, 0x10) = 1.5f;
    M2C_FIELD(self, f32 *, 0x14) = 0.24f;
  }
}
