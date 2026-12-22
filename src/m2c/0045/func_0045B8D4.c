#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_004432CC(s32);                         /* extern */

void func_0045B8D4(void *arg0)
{
  s32 var_s0;
  s32 var_s1;
  s32 var_t5;
  int new_var2;
  int new_var;
  s8 *temp_t7;
  void *var_t6;
  var_s0 = arg0 + 0x20;
  new_var2 = 0;
  var_s1 = 2;
  do
  {
    var_s1 -= 1;
    func_004432CC(var_s0);
    var_s0 += 0x290;
  }
  while (var_s1 != (-1));
  var_t5 = new_var2;
  var_t6 = arg0;
  do
  {
    temp_t7 = arg0 + var_t5;
    new_var = 1;
    *((s32 *) (((s8 *) var_t6) + 4)) = 0;
    *((s32 *) (((s8 *) var_t6) + 0x10)) = (float) 0;
    var_t5 += new_var;
 do { *temp_t7 = new_var2; var_t6 += 4; } while (new_var2);
  }
  while (var_t5 < 3);
}
