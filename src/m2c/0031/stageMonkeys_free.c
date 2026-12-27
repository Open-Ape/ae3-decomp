#include "common.h"

/* Deletes the object held by a guarded function-local static pointer and clears the pointer. The object owns one
 * array, freed first. */
typedef struct {
    char *items;
} Holder;

void _ZdaPv(void *);
void _ZdlPv(void *);

extern s8 D_0072D520;
extern Holder *D_0072D528;

static inline void SafeDelete(Holder **pp)
{
    Holder *holder = *pp;

    if (holder != NULL) {
        if (holder->items != NULL) {
            _ZdaPv(holder->items);
        }
        _ZdlPv(holder);
    }
    *pp = NULL;
}

void stageMonkeys_free(void)
{
    if (D_0072D520 == 0) {
        D_0072D520 = 1;
        D_0072D528 = NULL;
    }
    SafeDelete(&D_0072D528);
}
