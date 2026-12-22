#include "common.h"
#include "m2c_macros.h"

#ifdef VERSION_SCPS_15096
void func_001E39D4(void *arg0)
{
    u64 color = M2C_FIELD(arg0, u64 *, 0x60);
    M2C_FIELD(arg0, u64 *, 0x80) = color & 0xFF;
    M2C_FIELD(arg0, u64 *, 0x88) = (color >> 8) & 0xFF;
    M2C_FIELD(arg0, u64 *, 0x90) = (color >> 16) & 0xFF;
    /* matching device: keep the 64-bit store before the low-word reload. */
    M2C_FIELD(arg0, volatile u64 *, 0x98) = (color >> 24) & 0xFF;
    M2C_FIELD(arg0, u64 *, 0xA0) = color >> 32;
    M2C_FIELD(arg0, u32 *, 0x6C) = M2C_FIELD(arg0, volatile u32 *, 0x98);
}
#else
void func_001E39D4(void *arg0)
{
  u32 temp_t4;
  u32 temp_t6;
  unsigned char new_var;
  temp_t6 = *((u32 *) (((s8 *) arg0) + 0x5C));
  *((s32 *) (((s8 *) arg0) + 0x88)) = 0x80;
  new_var = (s32) (temp_t6 & 0xFF);
  temp_t4 = temp_t6 >> 0x18;
  *((u32 *) (((s8 *) arg0) + 0x84)) = temp_t4;
  *((s32 *) (((s8 *) arg0) + 0x7C)) = (s32) ((temp_t6 >> 8) & 0xFF);
  *((s32 *) (((s8 *) arg0) + 0x80)) = (s32) ((temp_t6 >> 0x10) & 0xFF);
  *((u32 *) (((s8 *) arg0) + 0x64)) = temp_t4;
  *((s32 *) (((s8 *) arg0) + 0x78)) = new_var;
}
#endif
