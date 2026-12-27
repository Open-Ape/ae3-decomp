#include "common.h"

/* Marks all four places for spheres as empty. */
void HitSpheres_clear(s32 *arg0)
{
  int new_var;
  s32 *var_a0;
  u32 var_t6;
  var_a0 = arg0;
  var_t6 = 0;
  do
  {
    new_var = 4;
    new_var = 1;
    *var_a0 = 0;
    var_t6 += new_var;
    var_a0 += new_var;
  }
  while (var_t6 < 4U);
}
