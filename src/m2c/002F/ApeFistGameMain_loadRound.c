#include "common.h"

typedef struct {
    u8 pad[0xCA8];
    s32 slot[2];
} S_002F3040;

void ApeFistGameMain_loadArena(S_002F3040 *p);
void ApeFistGameMain_loadFighter(S_002F3040 *p, s32 i);

/* Called before a round: loads the arena and the models of those apes that are not there yet. */
void ApeFistGameMain_loadRound(S_002F3040 *p)
{
    s32 i;

    ApeFistGameMain_loadArena(p);
    for (i = 0; i < 2; i++) {
        if (p->slot[i] == 0) {
            ApeFistGameMain_loadFighter(p, i);
        }
    }
}
