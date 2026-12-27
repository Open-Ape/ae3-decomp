#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Prepares the record of a net or club in the hand of a monkey: its kind, no figure and no model yet, and time 0. */
void MonkeyGadget_construct(void *arg0, s32 arg1)
{
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 4)) = 0;
  *((s32 *) (((s8 *) arg0) + 8)) = 0;
  *((s32 *) (((s8 *) arg0) + 0)) = arg1;
}
