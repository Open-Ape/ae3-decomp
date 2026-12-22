#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004D9A50(void *);                      /* extern */

void func_00532610(void *arg0, s32 arg1)
{
  s32 var_t5;
  void *var_t6;
  void *new_var;
  int new_var2;
  new_var2 = 0;
  var_t6 = arg0 + 0x10;
  var_t5 = 1;
 do { *((s32 *) (((s8 *) arg0) + new_var2)) = arg1; new_var = arg0; do { *((s8 *) (((s8 *) var_t6) + new_var2)) = new_var2; *((s32 *) (((s8 *) var_t6) + 8)) = -1; var_t5 -= 1; *((s32 *) (((s8 *) var_t6) + 0x40)) = new_var2; var_t6 += 0x50; } while (var_t5 != (-1)); } while (new_var2);
  *((s8 *) (((s8 *) arg0) + 0xB0)) = new_var2;
  func_004D9A50(arg0 + 0xB8);
  func_004D9A50(arg0 + 0x118);
  func_004D9A50(arg0 + 0x178);
  *((s8 *) (((s8 *) new_var) + 0x1E0)) = new_var2;
}
