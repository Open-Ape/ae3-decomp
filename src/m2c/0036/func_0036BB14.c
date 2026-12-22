#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00626C68(void **);                     /* extern */
M2C_UNK func_00626C70(M2C_UNK *);                   /* extern */
M2C_UNK func_00626D48(void *, M2C_UNK *);           /* extern */
extern void *D_00744D78;
extern M2C_UNK D_00772900;

void func_0036BB14(s32 arg0, s32 arg1)
{
  u8 sp[0x10];
  s32 temp_s0;
  int new_var;
  M2C_UNK *new_var3;
  int new_var2;
  temp_s0 = arg1 ^ 0xFFFF;
  if ((temp_s0 | ((long) (arg0 ^ 1))) == 0)
  {
    new_var3 = &D_00772900;
    new_var2 = (*((s32 *) (((s8 *) new_var3) + 8))) + 1;
    D_00744D78 = new_var3;
    D_00744D78 = D_00744D78 + 0xC;
    new_var = new_var2;
    *((s32 *) (((s8 *) new_var3) + 8)) = (s32) new_var;
    func_00626C70(sp);
  }
  if ((temp_s0 | arg0) == (0xFFFF * 0))
  {
    func_00626D48(D_00744D78 - 0xC, sp);
    func_00626C70(sp);
    func_00626C68(&D_00744D78);
  }
}
