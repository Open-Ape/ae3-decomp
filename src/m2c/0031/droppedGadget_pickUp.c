#include "common.h"
#include "dropped_gadget.h"
#include "game/entity/parts.h"

/* Name size and virtual slots inferred from the two lookups. */
typedef struct { s128 a, b; } Name;

extern s128 D_00708940; /* "main_player" */
extern const Name D_00708950, D_00708970;

Entity *getPlayer(void);
s32 *getStageValues(void);
void Variables_setNumber(s32 *, s32, s32);
void *_Znwj(u32);
void MonkeyGadget_construct(void *, s32);

/* Lets a monkey pick up the gadget that lies there: takes it from the ground, notes the monkey and makes the object for
   it. */
void *droppedGadget_pickUp(s32 id)
{
    Entity *player = getPlayer();
    MainPlayerPart *mainPlayer = player->vtable->query(player, D_00708940);
    Name name;
    void *obj;
    droppedGadget_lookUp(&D_00696CA0);
    if (D_00696CA0.lies) {
        mainPlayer->vtable->removeDropped(mainPlayer, 2);
        s32 *p = getStageValues();
        name = D_00708950;
        Variables_setNumber(p, (s32)&name, id);
        D_00696CA0.known = 0;
        obj = _Znwj(0x10);
        MonkeyGadget_construct(obj, DROPPED_NET);
        return obj;
    }
    droppedGadget_lookUp(&D_00696CD0);
    if (D_00696CD0.lies) {
        mainPlayer->vtable->removeDropped(mainPlayer, 1);
        s32 *p = getStageValues();
        name = D_00708970;
        Variables_setNumber(p, (s32)&name, id);
        D_00696CD0.known = 0;
        obj = _Znwj(0x10);
        MonkeyGadget_construct(obj, DROPPED_CLUB);
        return obj;
    }
    return NULL;
}
