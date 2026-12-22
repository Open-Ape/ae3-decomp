#include "common.h"
#include "m2c_macros.h"

struct Name;
struct Matrix_00277E6C func_00277E6C(void *, const struct Name *);  /* extern */
M2C_UNK func_004B4DD0(s32);                         /* extern */
void func_001863A0(void *arg0, s32 arg1, s128 *arg2, f32 fparg0); /* static */

void func_00186230(void *arg0, s32 arg1, s128 *arg2, f32 fparg0)
{
  s32 var_s0;
  s32 var_t6;
  s32 var_s2;
  var_s0 = arg0 + 0x50;
  var_s2 = (var_t6 = 2);
  func_004B4DD0(arg0 + 0x10);
  do
  {
    var_s2 -= 1;
    func_004B4DD0(var_s0);
    var_s0 += 0x40;
  }
  while (var_s2 != (-1));
  if (1)
  {
    var_s2 = 1;
  }
  do
  {
    var_t6 -= 1;
  }
  while (var_t6 != (-1));
  *((s32 *) (((s8 *) arg0) + 0x140)) = arg1;
  func_001863A0(arg0, arg1, arg2, fparg0);
}
