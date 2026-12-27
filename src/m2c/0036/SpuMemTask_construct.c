#include "common.h"
#include "m2c_macros.h"

M2C_UNK CTask_construct_base(void *, s32);
s32 SHandle_none();
M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK SpuMemTask_vtable;

/* Makes a task for one block of sound memory of the given kind; it has no address until SpuMemTask_allocate runs. */
void SpuMemTask_construct(void *arg0, s32 arg1)
{
  int new_var;
  M2C_UNK **temp_v0;
  CTask_construct_base(arg0, SHandle_none());
  *((M2C_UNK **) (((s8 *) arg0) + 0)) = &SpuMemTask_vtable;
  temp_v0 = operator_new(0xC);
 new_var = 0; do { *((s32 *) (((s8 *) temp_v0) + 4)) = arg1; *((M2C_UNK ***) (((s8 *) arg0) + 0x14)) = temp_v0; *((M2C_UNK **) (((s8 *) temp_v0) + new_var)) = (M2C_UNK *) (-1); } while (new_var);
  *((s8 *) (((s8 *) temp_v0) + 8)) = new_var;
}
