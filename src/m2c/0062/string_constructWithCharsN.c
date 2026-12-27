#include "common.h"
#include "m2c_macros.h"

void *string_S_construct_constCharRange(M2C_UNK *, s32, M2C_UNK *, M2C_UNK);
M2C_UNK string_Alloc_hider_construct(void **, void *, M2C_UNK *);

/* Constructs a string from exactly the requested number of characters, including any embedded nulls. */
void string_constructWithCharsN(void **arg0, M2C_UNK *arg1, s32 arg2, M2C_UNK *arg3)
{
  void **new_var;
  void **new_var2;
  new_var = arg0;
  new_var2 = new_var;
  string_Alloc_hider_construct(new_var2, string_S_construct_constCharRange(*(new_var = &arg1), (*new_var) + arg2, arg3, 0), arg3);
}
