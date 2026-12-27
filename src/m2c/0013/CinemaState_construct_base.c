#include "common.h"

/* Constructor copy for derived classes: no current and no next step. */
void CinemaState_construct_base(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s8 *) (((s8 *) arg0) + 4)) = 1;
  *((s8 *) (((s8 *) arg0) + 0x10)) = 1;
}
