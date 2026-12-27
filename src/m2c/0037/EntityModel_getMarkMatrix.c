#include "common.h"

typedef struct { u128 lo, hi; } Name;

void *Model_getMarks(void *);
s32 LocatorSet_find(void *, const void *);
s32 LocatorSet_getMatrix();

/* Finds a named mark of the model and gives its world matrix; false if the model has no such mark. */
s32 EntityModel_getMarkMatrix(void ***owner, const Name *key, s32 mode)
{
    Name copy = *key;
    void *table = Model_getMarks(**owner);
    /* matching device: hold the predicate separately from the lookup result. */
    register s32 result asm("t7") = 0;
    if (table) {
        s32 id = LocatorSet_find(table, &copy);
        result = 0;
        if (id >= 0) {
            LocatorSet_getMatrix(table, id, mode);
            result = 1;
        }
    }
    __asm__("" : "+r"(result));
    return result;
}
