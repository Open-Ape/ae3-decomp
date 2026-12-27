#include "common.h"
#include "game/enemies/Elephant.h"

typedef struct Timer { u8 pad[0x74]; } Timer;

extern u8 gameRandom[];
void enemy_ActionMachine_dispatch(Timer *t, s32 v);
s32 Random_int(void *a, s32 b, s32 c);

/* Chooses a rush if inactive, otherwise uses range and chance to select an approach, trample, suction or rush. */
s32 Elephant_onSwitchStrategy(Elephant *s) {
    u32 b;
    *(s32 *)&s->mover_handler = 0;
    enemy_ActionMachine_dispatch((Timer *)&s->mover_steps, 1);
    *(s32 *)&s->handler = 0;
    enemy_ActionMachine_dispatch((Timer *)&s->steps, 1);
    enemy_ActionMachine_dispatch((Timer *)&s->link5A4, 1);
    if (s->active == 0) {
        return 4;
    }
    b = (u32)s->buttons;
    s->latched = b;
    if ((u8)(b & 1)) {
        return Random_int(gameRandom, 0, 8) == 2 ? 4 : 1;
    }
    if (b & 2) {
        return Random_int(gameRandom, 0, 5) == 2 ? 4 : 2;
    }
    return 0;
}
