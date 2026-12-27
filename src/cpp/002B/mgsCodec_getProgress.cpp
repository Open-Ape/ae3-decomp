#include "common.h"
typedef int v4si __attribute__((vector_size(16)));

struct Name { v4si a, b; Name() {} Name(const Name &o) : a(o.a), b(o.b) {} };

extern "C" {
extern Name D_006F9150;
void *getGameValues(void) throw();
Name Variables_getText(void *x, Name n) throw();
}

/* Returns the name of the area of Mesal Gear Solid that the player last moved on to; empty before the first radio call. */
extern "C" Name mgsCodec_getProgress(void)
{
    return Variables_getText(getGameValues(), D_006F9150);
}
