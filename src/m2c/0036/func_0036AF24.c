#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(void *, s32);                 /* extern */
M2C_UNK func_001F23F0(s32, M2C_UNK);                /* extern */
M2C_UNK func_001F24D4(s32);                         /* extern */
s32 func_001F273C(s32);                             /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
extern M2C_UNK D_006B3FE8;
extern M2C_UNK D_00772900;

void func_0036AF24(void *arg0)
{
  s8 *new_var2;
  u8 sp[0x10];
  void *new_var;
  s32 temp_s3;
  void *temp_s2;
  temp_s3 = arg0 + 0x18;
  func_001EF084(new_var = arg0, func_003705AC());
  new_var2 = &D_00772900;
  temp_s2 = new_var2 + 0xC;
  *((M2C_UNK **) (((s8 *) new_var) + 0)) = &D_006B3FE8;
  func_001F24D4(temp_s3);
  *((void **) (((s8 *) new_var) + 0x1C)) = temp_s2;
  *((s32 *) (((s8 *) new_var2) + 8)) = (s32) ((*((s32 *) (((s8 *) new_var2) + 8))) + 1);
  func_00626C70(sp);
  *((s32 *) (((s8 *) new_var) + 0x20)) = 0;
  new_var2 = (s8 *) new_var2;
  *((void **) (((s8 *) new_var) + 0x24)) = temp_s2;
  *((s32 *) (new_var2 + 8)) = (s32) ((*((s32 *) (new_var2 + 8))) + 1);
  func_00626C70(sp);
  *((s32 *) (((s8 *) new_var) + 0x14)) = 0;
  func_001F23F0(func_001F273C(temp_s3), 3);
  *((s32 *) (((s8 *) new_var) + 0x28)) = 0;
}
