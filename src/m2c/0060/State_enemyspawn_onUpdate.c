#include "common.h"

typedef struct { s32 f0; f32 time; } Timer;
typedef struct {
    u8 pad0[0x5C];
    u8 f5C[0x7A];
    u8 fD6;
    u8 padD7[0x11];
    Timer tm;
    u8 fF0[0x24];
    u8 f114[4];
} State_enemyspawn;

extern f32 game_pictureTime;
void EnemyGenerator_update(void *);
void State_enemyspawn_updateManager(State_enemyspawn *);
void enemySpawn_releaseEnemy(void *);
void EnemySpawn_AnimTimer_update(void *);
void EnemySpawn_TriggerWatcher_update(void *);

void State_enemyspawn_onUpdate(State_enemyspawn *p)
{
    f32 zero;
    EnemyGenerator_update(p->f5C);
    if (p->fD6)
        State_enemyspawn_updateManager(p);
    zero = 0.0f;
    if (p->tm.time != zero) {
        Timer *t = &p->tm;
        /* matching device: preserve the neighboring load and store order. */
        __asm__ volatile("");
        p->tm.time -= game_pictureTime;
        if (p->tm.time <= zero) {
            enemySpawn_releaseEnemy(t);
            p->tm.time = zero;
        }
    }
    EnemySpawn_AnimTimer_update(p->fF0);
    EnemySpawn_TriggerWatcher_update(p->f114);
}
