#include "common.h"

typedef struct { u8 pad[0x6F0]; s32 h6F0; u8 pad2[0x1EC]; u8 a8E0[4]; } S;
void enemy_MonkeyRider_dismount(void *);

/* Releases any rider as a separate monkey when the loader breaks apart and clears the boarding count. */
void PowerLoader_releaseRider(S *p) {
    s32 i;
    for (i = 0; i < p->h6F0; i++) {
    }
    enemy_MonkeyRider_dismount(p->a8E0);
    p->h6F0 = 0;
}
