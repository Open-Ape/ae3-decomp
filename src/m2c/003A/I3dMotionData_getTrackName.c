#include "common.h"

typedef struct {
    s32 val;
    s32 pad[2];
} Entry003A7898;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x6];
    Entry003A7898 *entries;
} Obj003A7898;

s32 I3dMotionData_checkMagic(void *arg0);

/* Returns the name of a track, which is the name of the node it moves, or 0 for a wrong file or index. */
s32 I3dMotionData_getTrackName(Obj003A7898 *obj, u16 idx)
{
    if (I3dMotionData_checkMagic(obj) != 0) return 0;
    if (idx < obj->count) return obj->entries[idx].val;
    return 0;
}
