#include "common.h"

/* True if the number of a spawner is among the ones that were drawn for this round. */
int State_enemyspawn_isDrawn(void *self, int *p, int n, int key) {
    int i;
    for (i = 0; i < n; ++i)
        if (*p++ == key)
            return 1;
    return 0;
}
