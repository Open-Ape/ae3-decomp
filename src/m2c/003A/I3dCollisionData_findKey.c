#include "common.h"
#include <string.h>

/* Returns the index of a key name such as coll_wall in a collision file, or -1; queries use it to select meshes. */
int I3dCollisionData_findKey(u8 *p, const char *s) {
    int i;
    int count = *(u16 *)(p + 0x16);
    for (i = 0; i < count; ++i) {
        if (!strcmp(s, (*(char ***)(p + 0x1C))[i])) return i;
    }
    return -1;
}
