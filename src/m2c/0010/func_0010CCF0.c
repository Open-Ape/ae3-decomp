#include "common.h"
#include "m2c_macros.h"

void func_0010CCF0(void **arg0)
{
  s8 *new_var2;
  s8 *new_var3;
  M2C_UNK (*new_var)();
  if (new_var2)
  {
    new_var2 = (s8 *) (*arg0);
    new_var3 = new_var2;
    new_var3 = new_var3 + 0xC;
    new_var = *((M2C_UNK (**)()) new_var3);
    new_var();
  }
  else
  {
    new_var2 = (s8 *) (*arg0);
    new_var3 = new_var2;
    new_var3 = new_var3 + 0xC;
    new_var = *((M2C_UNK (**)()) new_var3);
    new_var();
  }
}
