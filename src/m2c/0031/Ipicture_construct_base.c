#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Copy of the constructor of a single picture for derived classes; nothing calls it. */
void Ipicture_construct_base(void *arg0)
{
  *((s8 *) (((s8 *) arg0) + 0x15)) = 0;
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = -1;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 0;
  *((s8 *) (((s8 *) arg0) + 0x14)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = -1;
}
