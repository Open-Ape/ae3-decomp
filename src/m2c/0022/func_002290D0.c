#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025D074(void *);                      /* extern */
s32 func_0025D3CC(void *, M2C_UNK);                 /* extern */
void **func_0041B800(M2C_UNK);                      /* extern */
extern s32 D_00647C38;

void func_002290D0(void ***arg0)
{
  u8 sp[0x30];
  void **temp_v0;
  func_0025D074(sp);
  D_00647C38 = func_0025D3CC(sp, -1);
  temp_v0 = func_0041B800(0xC);
  *arg0 = temp_v0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((void **) (((s8 *) temp_v0) + 0)) = 0;
}
