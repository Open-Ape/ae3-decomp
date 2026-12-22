#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0028F3D8(M2C_UNK **, f32);             /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
M2C_UNK func_005229FC(void *);                      /* extern */
M2C_UNK func_00522A04(M2C_UNK **, void *);          /* extern */
extern M2C_UNK **D_00691FC8;
extern s8 D_00691FD0;

void func_0028FB88(f32 fparg0)
{
  u8 sp[0x10];
  M2C_UNK **temp_v0;
  if (D_00691FC8 == 0)
  {
    temp_v0 = func_0041B800(0x18);
    func_00522A04(temp_v0, sp);
    func_005229FC(sp);
    D_00691FC8 = temp_v0;
    *((s32 *) (((s8 *) temp_v0) + 0xC)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x10)) = 0;
    *((s32 *) (((s8 *) temp_v0) + 0x14)) = 0;
  }
  if (temp_v0)
  {
    func_0028F3D8(D_00691FC8, fparg0);
    D_00691FD0 = 1;
  }
  else
  {
    func_0028F3D8(D_00691FC8, fparg0);
    D_00691FD0 = 1;
  }
}
