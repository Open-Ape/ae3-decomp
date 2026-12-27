#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
M2C_UNK AimTarget_construct_base(M2C_UNK **, s32, s32, f32);
extern M2C_UNK LockTarget_vtable;

/* Makes the entry for an entity that a search has chosen for a list of locked targets. */
M2C_UNK **LockList_createTarget(s32 arg0, s32 arg1, s32 arg2, void *arg3)
{
  M2C_UNK *new_var;
  M2C_UNK **temp_v0;
  temp_v0 = operator_new(0x70);
  new_var = &LockTarget_vtable;
  AimTarget_construct_base(temp_v0, arg1, arg2, *((f32 *) (((s8 *) arg3) + 0x20)));
  *temp_v0 = new_var;
  return temp_v0;
}
