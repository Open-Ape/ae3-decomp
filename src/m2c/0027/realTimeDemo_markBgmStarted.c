#include "demo_player.h"

/* Marks the stage music as already started, so that the demo does not start it itself, either because it plays already
 * or because it is not wanted. */
void realTimeDemo_markBgmStarted(void)
{
    D_00649DB0->started = 1;
}
