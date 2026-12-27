#include "demo_player.h"

void motStream_clear(void);
void DemoPlayer_closeStream(DemoPlayer *);

/* Ends the stream of the scene. */
void realTimeDemo_closeStream(void)
{
    DemoPlayer_closeStream(D_00649DB0);
    motStream_clear();
}
