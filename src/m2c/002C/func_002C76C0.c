#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0023FD3C(void *, M2C_UNK *, M2C_UNK *, f32); /* extern */
M2C_UNK func_0023FEB8(void *);                      /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *); /* extern */
extern M2C_UNK D_006FADD0;
extern M2C_UNK D_006FADE0;

void func_002C76C0(void *arg0, void *arg1)
{
  f32 temp_f0;
  u8 new_var2;
  f32 temp_f2;
  f32 temp_f2_2;
  s8 *new_var;
  temp_f2_2 = *((f32 *) (((s8 *) arg0) + 0x218));
  temp_f2 = temp_f2_2;
  temp_f0 = *((f32 *) (((s8 *) arg0) + 0x21C));
  new_var = ((s8 *) arg0) + 0x220;
  if (temp_f2 != temp_f0)
  {
    temp_f2_2 = ((temp_f0 - temp_f2) * (*((f32 *) new_var))) + temp_f2;
    new_var2 = *((u8 *) (((s8 *) arg1) + 0x1D));
    *((f32 *) (((s8 *) arg0) + 0x218)) = temp_f2_2;
    if (new_var2 != 0)
    {
      func_0023FD3C(arg1, &D_006FADD0, &D_006FADE0, temp_f2_2);
      func_0023FEB8(arg1);
    }
  }
}
