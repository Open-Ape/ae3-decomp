#include "common.h"

typedef struct {
    s32 val;
    s32 pad[2];
} Entry003A7988;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x6];
    Entry003A7988 *entries;
} Obj003A7988;

s32 I3dMotionData_checkMagic(void *arg0);

/* Returns the entry of a track in a motion file, or 0 for a wrong file or index. */
Entry003A7988 *I3dMotionData_getTrack(Obj003A7988 *obj, u16 idx)
{
    if (I3dMotionData_checkMagic(obj) != 0) return 0;
    if (idx < obj->count) return &obj->entries[idx];
    return 0;
}
