#include "demo_player.h"

void DemoPlayer_destruct(DemoPlayer *); /* the destructor */
void operator_delete(void *);
void *operator_new(u32);
void DemoPlayer_construct(DemoPlayer *); /* the constructor */
void DemoPlayer_load(DemoPlayer *, const char *name, u8 kind);

/* Loads a scene; the last one is deleted. */
void realTimeDemo_load(const char *name, u8 kind)
{
    DemoPlayer *player = D_00649DB0;
    if (player != NULL) {
        DemoPlayer_destruct(player);
        operator_delete(player);
    }
    player = operator_new(sizeof(DemoPlayer));
    DemoPlayer_construct(player);
    D_00649DB0 = player;
    DemoPlayer_load(player, name, kind);
}
