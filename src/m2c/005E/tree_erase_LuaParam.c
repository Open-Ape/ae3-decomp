#include "common.h"
#include "m2c_macros.h"

void free(void *);
M2C_UNK string_destruct(void *);

/* Frees a node of the map of lua_param with everything below it, not the values. */
void tree_erase_LuaParam(s32 arg0, void *arg1)
{
  void *temp_s0;
  if (arg1 != 0)
  {
    arg1 = arg1;
    do
    {
      tree_erase_LuaParam(arg0, *((void **) (((s8 *) arg1) + 0xC)));
      temp_s0 = *((void **) (((s8 *) arg1) + 8));
      string_destruct(arg1 + 0x10);
      free(arg1);
      arg1 = temp_s0;
    }
    while (temp_s0 != 0);
  }
}
