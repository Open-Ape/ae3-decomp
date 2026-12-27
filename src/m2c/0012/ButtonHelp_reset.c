#include "common.h"

/* Starts the button help without any buttons on the screen. */
void ButtonHelp_reset(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0x18)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x10)) = 8;
  *((s32 *) (((s8 *) arg0) + 0x14)) = 8;
}
