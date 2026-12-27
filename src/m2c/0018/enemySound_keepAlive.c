#include "common.h"

typedef struct { void *h0; } S;
s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void SoundEffect_keepAlive(void *);

/* Refreshes a live sound during enemy updates and returns zero if its handle has expired. */
s32 enemySound_keepAlive(S *p) {
    if ((u8)SHandle_isAlive(p->h0) == 0) {
        return 0;
    }
    SHandle_h2p(p->h0);
    SoundEffect_keepAlive(SHandle_h2p(p->h0));
    return 1;
}
