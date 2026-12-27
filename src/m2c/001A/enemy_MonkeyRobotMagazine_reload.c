#include "common.h"

/* Shows the magazine and clears its drop timer and collision count so it follows the arm again. */
void enemy_MonkeyRobotMagazine_reload(void *arg0)
{
  *((s8 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0xA4)))) + 0x30)) = 1;
  *((s32 *) (((s8 *) arg0) + 0xAC)) = 0;
  *((s32 *) (((s8 *) arg0) + 0xA8)) = 0;
}
