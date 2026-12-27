#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(void *);
M2C_UNK vector_deleteAll_EventFlagList(s32, s32, M2C_UNK);
M2C_UNK tree_destruct_EventFlagList(void *);
void vector_destruct_EventFlagList(s32);
extern M2C_UNK EvInterface_vtable;

/* Frees the event part of an object with all lists of waiting orders. */
void EvInterface_destruct(void *arg0)
{
  void *new_var;
  s8 **new_var3;
  void *temp_s0;
  s8 *new_var2;
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &EvInterface_vtable;
  temp_s0 = *((void **) (((s8 *) arg0) + 4));
  if (temp_s0 != 0)
  {
    new_var = temp_s0;
    new_var2 = ((s8 *) temp_s0) + 0xC;
    new_var3 = &new_var2;
    vector_deleteAll_EventFlagList(*((s32 *) (*new_var3)), *((s32 *) (((s8 *) new_var) + 0x10)), 0);
    vector_destruct_EventFlagList(temp_s0 + 0xC);
    tree_destruct_EventFlagList(temp_s0);
    operator_delete(new_var);
  }
}
