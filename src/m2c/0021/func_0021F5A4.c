#include "common.h"
#include "m2c_macros.h"

void **func_0041B800(M2C_UNK);                      /* extern */
void *func_0044E280(M2C_UNK);                       /* extern */
void *malloc(M2C_UNK);                              /* extern */

void func_0021F5A4(void *arg0, s32 arg1)
{
  u8 sp[0x10];
  void **temp_s0;
  char new_var;
  void *var_v0;
  new_var = 0;
  *((s32 *) (((s8 *) arg0) + new_var)) = arg1;
  temp_s0 = func_0041B800(4);
  var_v0 = malloc(0xC);
  if (var_v0 == 0)
  {
    var_v0 = func_0044E280(0xC);
  }
  *((void ***) (((s8 *) arg0) + 4)) = temp_s0;
 do { *temp_s0 = var_v0; } while (new_var);
  *((void **) (((s8 *) var_v0) + 4)) = var_v0;
  *((void **) (((s8 *) var_v0) + new_var)) = var_v0;
}
