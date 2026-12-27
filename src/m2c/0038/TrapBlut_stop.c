#include "common.h"

/* Stops the command list and puts it back to its first line without a loop. */
void TrapBlut_stop(void **arg0)
{
  void *temp_t7;
  temp_t7 = *arg0;
  *((s32 *) (((s8 *) temp_t7) + 0x478)) = (*((s32 *) (((s8 *) temp_t7) + 0x47C)) = (*((s8 *) (((s8 *) temp_t7) + 0x470)) = (*((s32 *) (((s8 *) temp_t7) + 0x28)) = (*((s32 *) (((s8 *) temp_t7) + 0x474)) = 0))));
  *((s32 *) (((s8 *) temp_t7) + 0x2C)) = 2;
}
