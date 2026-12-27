#include "common.h"
#include "m2c_macros.h"

M2C_UNK *operator_new(M2C_UNK);

/* Stores the owner and makes an empty list of spring settings; nobody calls this copy. */
void SpringHolder_construct_base(void *arg0, unsigned int arg1)
{
  int new_var;
  u8 sp[0x10];
  M2C_UNK *temp_v0;
  new_var = 0;
  *((s32 *) (((s8 *) arg0) + new_var)) = arg1;
  *((M2C_UNK **) (((s8 *) arg0) + 4)) = new_var;
  temp_v0 = operator_new(0xC);
  *((M2C_UNK **) (((s8 *) arg0) + 4)) = temp_v0;
  *((M2C_UNK **) (((s8 *) temp_v0) + new_var)) = new_var;
 do { *((s32 *) (((s8 *) temp_v0) + 4)) = new_var; } while (new_var);
  *((s32 *) (((s8 *) temp_v0) + 8)) = new_var;
}
