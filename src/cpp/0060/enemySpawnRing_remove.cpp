#include "common.h"

#define NEXT(n) (*(u8 **)((n) + 0x40))
#define PREV(n) (*(u8 **)((n) + 0x44))

/* Takes an enemy spawner out of the ring of all spawners; called when it is destroyed. */
extern "C" void enemySpawnRing_remove(void *list, u8 *n, u8 **head)
{
    u8 *next = NEXT(n);
    if (next == n) {
        *head = 0;
        return;
    }
    u8 *prev = PREV(n);
    if (*head == n) {
        *head = prev;
    }
    PREV(next) = PREV(n);
    NEXT(prev) = NEXT(n);
}
