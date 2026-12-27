#include "common.h"

int enemy_getCount(void);
void State_enemyspawn_startRandomSpawners(void *, int);

/* For the leading spawner: starts the next round when all enemies are gone, and switches its trigger on after the last
 * round. */
void State_enemyspawn_updateManager(void *p) {
    if (*(u8 *)(p + 0xD7) && !enemy_getCount()) {
        if (*(int *)(p + 0xDC) > 0) {
            State_enemyspawn_startRandomSpawners(p, *(int *)(p + 0xD8));
            --*(int *)(p + 0xDC);
        } else {
            void *obj = *(void **)(p + 0x14) + 0x5F0;
            (**(void (***)(void *, int))obj)(obj, 1);
        }
    }
}
