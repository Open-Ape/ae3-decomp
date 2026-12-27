#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK (*D_00745F88)(s32, M2C_UNK);

/* Makes a list of queue entries empty; the head itself counts as the last entry then. */
void DrawQueue_clearList(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
 do { *((s32 *) (((s8 *) arg0) + 4)) = 0; } while (0);
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((void **) (((s8 *) arg0) + 0xC)) = arg0;
}
