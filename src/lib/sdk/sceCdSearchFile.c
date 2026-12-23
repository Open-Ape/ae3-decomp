#include "common.h"

/* sceCdSearchFile(fp, name): searches layer 0. */
int sceCdLayerSearchFile(void *fp, const char *name, int layer);

int sceCdSearchFile(void *fp, const char *name)
{
    int found = sceCdLayerSearchFile(fp, name, 0);
    /* matching device: keep the last call from becoming a tail jump. */
    __asm__("");
    return found;
}
