#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_construct_base(void *, s32);
M2C_UNK State_set(s32, M2C_UNK);
M2C_UNK StateStack_construct(s32);
s32 StateStack_current(s32);
s32 SHandle_none();
M2C_UNK allocator_destruct_Char(M2C_UNK *);
extern M2C_UNK SoundMonitor_BgmTask_vtable;
extern M2C_UNK D_00772900;

/* Makes a debug task for music with two empty names and no song; nothing in the finished game does this. */
void SoundMonitor_BgmTask_construct(void *arg0)
{
  s8 *new_var2;
  u8 sp[0x10];
  void *new_var;
  s32 temp_s3;
  void *temp_s2;
  temp_s3 = arg0 + 0x18;
  CTask_construct_base(new_var = arg0, SHandle_none());
  new_var2 = &D_00772900;
  temp_s2 = new_var2 + 0xC;
  *((M2C_UNK **) (((s8 *) new_var) + 0)) = &SoundMonitor_BgmTask_vtable;
  StateStack_construct(temp_s3);
  *((void **) (((s8 *) new_var) + 0x1C)) = temp_s2;
  *((s32 *) (((s8 *) new_var2) + 8)) = (s32) ((*((s32 *) (((s8 *) new_var2) + 8))) + 1);
  allocator_destruct_Char(sp);
  *((s32 *) (((s8 *) new_var) + 0x20)) = 0;
  new_var2 = (s8 *) new_var2;
  *((void **) (((s8 *) new_var) + 0x24)) = temp_s2;
  *((s32 *) (new_var2 + 8)) = (s32) ((*((s32 *) (new_var2 + 8))) + 1);
  allocator_destruct_Char(sp);
  *((s32 *) (((s8 *) new_var) + 0x14)) = 0;
  State_set(StateStack_current(temp_s3), 3);
  *((s32 *) (((s8 *) new_var) + 0x28)) = 0;
}
