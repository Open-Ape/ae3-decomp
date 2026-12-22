#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0016CED8(void *, void *, f32);                            /* extern */
M2C_UNK func_0016D254(void *, void *, f32);                            /* extern */
struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);      /* extern */

void func_0016CE94(void *arg0, void *arg1, f32 argf0)
{
  void **new_var;
  int new_var2;
  ;
  new_var2 = 4;
  if ((*((f32 *) (((s8 *) (*(&arg0))) + 4))) != 0.0f)
  {
    if ((*((u8 *) (((s8 *) (*((void **) (((s8 *) arg1) + new_var2)))) + 0x388))) == 0)
    {
      func_0016CED8(arg0, arg1, argf0);
      return;
    }
    func_0016D254(arg0, arg1, argf0);
  }
}
