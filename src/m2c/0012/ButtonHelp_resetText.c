#include "common.h"

/* Clears the running text line of the button help and makes it visible. */
void ButtonHelp_resetText(void *arg0)
{
  *((s32 *) (((s8 *) arg0) + 0x2C)) = 0;
  *((s32 *) (((s8 *) arg0) + 0x34)) = (*((s8 *) (((s8 *) arg0) + 0x38)) = (*((s32 *) (((s8 *) arg0) + 0x28)) = (*((s32 *) (((s8 *) arg0) + 0x24)) = (*((s32 *) (((s8 *) arg0) + 0x20)) = (*((s32 *) (((s8 *) arg0) + 0x30)) = 0)))));
  *((s8 *) (((s8 *) arg0) + 0x39)) = 1;
}
