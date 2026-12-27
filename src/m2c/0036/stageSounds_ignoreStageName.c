#include "common.h"

typedef struct {
    u128 a, b;
} Name;

/* Has no effect in the finished game; it is told the name of the stage or boss that is being loaded. */
void stageSounds_ignoreStageName(Name *name)
{
    volatile Name copy; /* matching device: volatile, the copy is never read */

    copy.b = name->b;
    copy.a = name->a;
}


