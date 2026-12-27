#include "common.h"
#include "m2c_macros.h"

s32 string_S_construct_constCharRange(M2C_UNK *, void *, M2C_UNK *, M2C_UNK);
M2C_UNK string_Alloc_hider_construct(s32 *, s32, M2C_UNK *);
s32 strlen(M2C_UNK *);

/* Constructs a string from a null-terminated C string, excluding its terminator. */
void string_constructWithCString(s32 *arg0, M2C_UNK *arg1, M2C_UNK *arg2)
{
  M2C_UNK **new_var;
  s32 new_var2;
  void *var_a1;
  if (arg1 != 0)
  {
    new_var2 = strlen(arg1);
    var_a1 = arg1;
    var_a1 = var_a1 + new_var2;
  }
  else
  {
    var_a1 = 0;
  }
  new_var = &arg2;
  string_Alloc_hider_construct(arg0, string_S_construct_constCharRange(arg1, var_a1, *new_var, 0), *new_var);
}
