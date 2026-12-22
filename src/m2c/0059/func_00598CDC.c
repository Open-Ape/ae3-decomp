#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003327B0(M2C_UNK *, M2C_UNK *);        /* extern */
M2C_UNK func_0033BE88(void *, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
extern void *D_006971E0;
extern M2C_UNK D_006B2CE0;
extern M2C_UNK D_0070E518;

void func_00598CDC(void *arg0, s32 arg1)
{
  u8 sp[0x20];
  func_003327B0(sp, &D_0070E518);
  func_0033BE88(arg0, sp, sp, 0);
  *((s8 *) (((s8 *) arg0) + 0x74)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x75)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x76)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x6C)) = arg1;
  D_006971E0 = arg0;
  *((s32 *) (((s8 *) arg0) + 0x78)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x70)) = 7;
  *((s32 *) (((s8 *) arg0) + 0x7C)) = 0;
  *((s16 *) (((s8 *) arg0) + 0xC0)) = -1;
  *((s8 *) (((s8 *) arg0) + 0xC4)) = 0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B2CE0;
  *((s16 *) (((s8 *) arg0) + 0xC2)) = -1;
}
