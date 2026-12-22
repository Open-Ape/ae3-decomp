#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_001EF084(void *, s32);                 /* extern */
s32 func_003705AC();                                /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */
extern M2C_UNK D_006B3F58;

void func_00369704(void *arg0, s32 arg1)
{
  int new_var;
  M2C_UNK **temp_v0;
  func_001EF084(arg0, func_003705AC());
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &D_006B3F58;
  temp_v0 = func_0041B800(0xC);
 new_var = 0; do { *((s32 *) (((s8 *) temp_v0) + 4)) = arg1; *((M2C_UNK ***) (((s8 *) arg0) + 0x14)) = temp_v0; *((M2C_UNK **) (((s8 *) temp_v0) + new_var)) = (M2C_UNK *) (-1); } while (new_var);
  *((s8 *) (((s8 *) temp_v0) + 8)) = new_var;
}
