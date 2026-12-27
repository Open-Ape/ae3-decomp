#include "demo_player.h"

void motStream_stop(void);
void DemoPlayer_destruct(DemoPlayer *); /* the destructor */
void operator_delete(void *);

/* Removes the demo completely after it has been closed, when the scene is left or the stage goes on. */
/* Deletes the scene. */
void realTimeDemo_delete(void)
{
    DemoPlayer *player = D_00649DB0;
    if (player != NULL) {
        DemoPlayer_destruct(player);
        operator_delete(player);
    }
    D_00649DB0 = NULL;
    motStream_stop();
}
