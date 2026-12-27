#include "common.h"

typedef struct {
    u128 a, b;
} Name;

s32 SHandle_isAlive(void *);
void *SHandle_h2p(void *);
void SoundEffect_getName(void *, void *);
void SoundEffect_stop(void *, s32);

extern Name D_00713BD0;

typedef struct {
    u8 head[0x20];
    Name name;
} Query;

/* Stops a sound effect by its handle if it still exists; nothing calls it. */
void SoundEffectManager_stop(void *unused, void *target)
{
    if ((u8)SHandle_isAlive(target)) {
        Query q;
        SoundEffect_getName(&q, SHandle_h2p(target));
        q.name = D_00713BD0;
        SoundEffect_stop(SHandle_h2p(target), 1);
    }
}
