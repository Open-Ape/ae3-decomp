#include "dropped_gadget.h"
#include "game/entity/parts.h"

extern s32 navGraphs;
extern s128 D_00708940; /* "main_player" */
s32 NavGraph_findTriangle(s32, s128);
Entity *getPlayer(void);

/* Looks a gadget up, unless this has been done already. */
void droppedGadget_lookUp(DroppedGadget *self)
{
    if (!self->known) {
        self->lies = 0;
        self->known = 1;
        if (!self->waits) {
            Entity *player = getPlayer();
            MainPlayerPart *mainPlayer = player->vtable->query(player, D_00708940);
            if (mainPlayer != NULL) {
                if ((u8)mainPlayer->vtable->getDropped(mainPlayer, self->gadget, &self->seenAt, &self->position))
                    self->lies = NavGraph_findTriangle(navGraphs, self->position);
            }
        }
    }
}
