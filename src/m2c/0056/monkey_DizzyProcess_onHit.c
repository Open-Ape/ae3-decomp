#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00706A00;

s32 monkey_DizzyProcess_onHit(void *arg0)
{
  s32 temp_t5;
  M2C_UNK *new_var;
  s32 var_t4;
  temp_t5 = *((s32 *) (((s8 *) arg0) + 8));
  var_t4 = 0;
  new_var = &D_00706A00;
  if ((temp_t5 == (*((s32 *) (((s8 *) new_var) + 0)))) && (((*((s32 *) (((s8 *) arg0) + 0xC))) == (*((s32 *) (((s8 *) new_var) + 4)))) || (temp_t5 == 0)))
  {
    var_t4 = 1;
  }
  return (var_t4 == 0) ? (0) : (3);
}
