#include "common.h"
#include "dropped_gadget.h"
#include "game/entity/parts.h"

/* Name size and virtual slots inferred from the two lookups. */
typedef struct { s128 a, b; } Name;

extern s128 D_00708940; /* "main_player" */
extern const Name D_00708990, D_007089B0;
Entity *getPlayer(void);
s32 *getStageValues(void);
void Variables_setNumber(s32 *, s32, s32);
void MonkeyGadget_destruct(void *);
void _ZdlPv(void *);

void MonkeyGadget_throwAway(s32 *self, s128 first, s128 second)
{
    Entity *player = getPlayer();
    MainPlayerPart *mainPlayer = player->vtable->query(player, D_00708940);
    Name name;
    s32 mode;
    if (*self == DROPPED_NET) {
        mode = 2;
        s32 *p = getStageValues();
        name = D_00708990;
        Variables_setNumber(p, (s32)&name, -1);
        D_00696CA0.known = 0;
    } else {
        mode = 1;
        s32 *p = getStageValues();
        name = D_007089B0;
        Variables_setNumber(p, (s32)&name, -1);
        D_00696CD0.known = 0;
    }
    mainPlayer->vtable->placeDropped(mainPlayer, mode, first, second, 1);
    MonkeyGadget_destruct(self);
    _ZdlPv(self);
}
