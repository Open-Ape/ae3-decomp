#include "common.h"



/* Destroys a range of launcher entries, for which nothing has to be done. */
void vector_destroyRange_StrDemoLauncher(u8 *a, u8 *b)
{
    while (a != b) {
        a += 0x30;
    }
}
