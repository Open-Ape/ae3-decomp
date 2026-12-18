#include "common.h"
#include "m2c_macros.h"
s32 func_002E1E20();
typedef struct { s128 lo, hi; } Name;
f32 func_0054F6A4(void *, const Name *, f32, f32);
extern const f32 D_00635488;
extern Name D_006FDAE0;
extern M2C_UNK func_002DE070;

void func_002DA6B0(void *arg0)
{
  /* The field update and comparison suggest a progress value and duration. */
  f32 progress;
  Name name;
  f32 duration;
  s32 flags;
  s32 updatedFlags;
  if ((M2C_FIELD(arg0, f32 *, 0x71C)) == 0.0f)
  {
    name = D_006FDAE0;
    duration = func_0054F6A4(arg0, &name, 1.0f, 0.0f);
    /* matching device: constrain scheduling at this use. */
    __asm__ volatile("" : : "r"(arg0));
    M2C_FIELD(arg0, f32 *, 0x72C) = duration;
    /* matching device: keep the intermediate result store. */
    asm("" : "+r"(arg0));
    M2C_FIELD(arg0, f32 *, 0x72C) = (f32) (duration - D_00635488);
  }
  flags = M2C_FIELD(arg0, s32 *, 0x6F4);
  M2C_FIELD(arg0, s32 *, 0x700) = 7;
  if (flags & 0x01000000)
  {
    M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (flags | 0x40000000);
  }
  M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) ((M2C_FIELD(arg0, s32 *, 0x6F4)) | 0x20);
  if (func_002E1E20(arg0) != 0)
  {
    M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) ((M2C_FIELD(arg0, s32 *, 0x6F4)) & 0xBFFFFFFF);
  }
  else
  {
    updatedFlags = M2C_FIELD(arg0, s32 *, 0x6F4);
    M2C_FIELD(arg0, f32 *, 0x71C) = (f32) ((M2C_FIELD(arg0, f32 *, 0x71C)) + D_00635488);
    if (updatedFlags & 0x01800000)
    {
      M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (updatedFlags | 0x1008);
    }
    progress = M2C_FIELD(arg0, f32 *, 0x71C);
    if ((M2C_FIELD(arg0, f32 *, 0x72C)) <= progress)
    {
      M2C_FIELD(arg0, s32 *, 0x6F4) = (s32) (((M2C_FIELD(arg0, s32 *, 0x6F4)) | 0x10) & 0xBFFFFFFF);
      M2C_FIELD(arg0, f32 *, 0x71C) = 0.0f;
      *((M2C_UNK **) (((s8 *) arg0) + 0x740)) = &func_002DE070;
    }
  }
}
