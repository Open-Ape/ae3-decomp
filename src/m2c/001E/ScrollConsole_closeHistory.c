#include "common.h"

s32 ScrollConsole_setShowFlag(void *a0, s32 a1, s32 a2);
s32 scrollConsoles_remove(s32 a0);

/* Removes the gray copy for scrolling by hand and shows the console itself again; called when the square button is
 * pressed. */
void ScrollConsole_closeHistory(u8 *a0)
{
    ScrollConsole_setShowFlag(a0, 1, 1);
    scrollConsoles_remove(*(s32 *)(*(u8 **)(a0 + 0x50) + 0x34));
}
