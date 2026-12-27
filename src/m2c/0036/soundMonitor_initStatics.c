#include "common.h"
#include "m2c_macros.h"

M2C_UNK allocator_destruct_base_Char(void **);
M2C_UNK allocator_destruct_Char(M2C_UNK *);
M2C_UNK string_Rep_M_dispose(void *, M2C_UNK *);
extern void *D_00744D78;
extern M2C_UNK D_00772900;

/* Makes or destroys the one static text of this file, which nothing else uses. */
void soundMonitor_initStatics(s32 arg0, s32 arg1)
{
  u8 sp[0x10];
  s32 temp_s0;
  int new_var;
  M2C_UNK *new_var3;
  int new_var2;
  temp_s0 = arg1 ^ 0xFFFF;
  if ((temp_s0 | ((long) (arg0 ^ 1))) == 0)
  {
    new_var3 = &D_00772900;
    new_var2 = (*((s32 *) (((s8 *) new_var3) + 8))) + 1;
    D_00744D78 = new_var3;
    D_00744D78 = D_00744D78 + 0xC;
    new_var = new_var2;
    *((s32 *) (((s8 *) new_var3) + 8)) = (s32) new_var;
    allocator_destruct_Char(sp);
  }
  if ((temp_s0 | arg0) == (0xFFFF * 0))
  {
    string_Rep_M_dispose(D_00744D78 - 0xC, sp);
    allocator_destruct_Char(sp);
    allocator_destruct_base_Char(&D_00744D78);
  }
}
