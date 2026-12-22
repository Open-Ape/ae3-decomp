#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0027651C(void *, M2C_UNK);             /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */
M2C_UNK func_002782E0(void *);                      /* extern */
extern f32 D_00635488;

s32 func_00178DF4(void *arg0)
{
  f32 temp_f1;
  s8 *new_var;
  void **temp_a0;
  void *temp_t6;
  M2C_UNK (*new_var2)(void **, M2C_UNK);
  temp_t6 = *((void **) (((s8 *) arg0) + 8));
  temp_f1 = (*((f32 *) (((s8 *) temp_t6) + 0xC0))) - D_00635488;
  *((f32 *) (((s8 *) temp_t6) + 0xC0)) = temp_f1;
  new_var = ((s8 *) temp_t6) + 0x14;
  if (((*((u8 *) (((s8 *) temp_t6) + 0x6A4))) != 0) || (temp_f1 < 0.0f))
  {
    if (temp_f1)
    {
      func_0027651C(*((void **) new_var), 0);
      temp_a0 = *((void ***) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 8));
      new_var2 = *((M2C_UNK (**)(void **, M2C_UNK)) (((s8 *) (*temp_a0)) + 0x20));
      new_var2(temp_a0, 1);
    }
    else
    {
      func_0027651C(*((void **) new_var), 0);
      temp_a0 = *((void ***) (((s8 *) (*((void **) (((s8 *) arg0) + 8)))) + 8));
      new_var2 = *((M2C_UNK (**)(void **, M2C_UNK)) (((s8 *) (*temp_a0)) + 0x20));
      new_var2(temp_a0, 1);
    }
  }
  else
  {
    func_002782E0(*((void **) new_var));
  }
  return 0;
}
