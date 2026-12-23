#include "common.h"

void memclr(void *p, int n)
{
    char *c = p;
    while (n-- != 0) {
        *c++ = 0;
    }
}
