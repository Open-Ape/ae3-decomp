#include "common.h"

/* sceCdSearchFile(fp, name): searches layer 0. The callee is declared with a narrower return type than the
 * wrapper so 2.96 keeps the jal (no sibling call) like retail. */
u8 sceCdLayerSearchFile(void *fp, const char *name, int layer);

int sceCdSearchFile(void *fp, const char *name)
{
    return sceCdLayerSearchFile(fp, name, 0);
}
