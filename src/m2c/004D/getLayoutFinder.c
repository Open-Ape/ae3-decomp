#include "common.h"

/* Declared weak: retail annuls the load in the branch delay slot, which this compiler does only for a symbol
 * that may be absent. */
extern void *boss_cutinLoader __attribute__((weak));
extern void *operator_new(u32 n);

/* The one object that finds layouts by name in a directory; it is made at the first call. */
void *getLayoutFinder(void)
{
    if (boss_cutinLoader == 0) {
        boss_cutinLoader = operator_new(1);
    }
    return boss_cutinLoader;
}
