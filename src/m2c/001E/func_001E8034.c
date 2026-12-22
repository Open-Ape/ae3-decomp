#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK func_0049C148(M2C_UNK **);                  /* extern */
M2C_UNK func_004CC008(s32);                         /* extern */
M2C_UNK func_00626C70(M2C_UNK **);                  /* extern */
M2C_UNK func_00626D48(M2C_UNK *, M2C_UNK **);       /* extern */
void func_001EF33C(void *arg0);                     /* static */
extern M2C_UNK D_006AD5A8;

void func_001E8034(void *arg0)
{
  u8 sp[0x10];
  M2C_UNK **var_s2;
  void *var_s1;
  var_s1 = arg0;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006AD5A8;
  arg0 = *((M2C_UNK **) (((s8 *) arg0) + 0x14));
  var_s2 = arg0 + 8;
  if (arg0 != 0)
  {
    func_004CC008(arg0 + 0x10);
    func_00626D48((*((s32 *) (((s8 *) arg0) + 8))) - 0xC, sp);
    func_00626C70(sp);
    func_0049C148(var_s2);
    func_0041A3B0(arg0);
  }
  func_001EF33C(var_s1);
}
