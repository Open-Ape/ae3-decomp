#include "common.h"

typedef struct {
    u128 q[2];
} Name;
void *getMotionTable(Name *);
s32 MotionTable_find(void *, Name *);

/* Looks up the number of a loaded motion by its name; negative if there is none. */
s32 motion_findByName(Name *p)
{
    Name tmp = *p;
    return MotionTable_find(getMotionTable(p), &tmp);
}
