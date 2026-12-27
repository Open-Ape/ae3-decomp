#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);

/* Stores the owner and makes an empty list of fog settings; nobody calls this copy. */
void FogParamHolder_construct_base(void *arg0, s32 arg1)
{
  u8 sp[0x10];
  void *temp_v0;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
  temp_v0 = operator_new(0xC);
  *((void **) (((s8 *) arg0) + 4)) = temp_v0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 8)) = 0;
  *((s32 *) (((s8 *) temp_v0) + 0)) = 0;
}
