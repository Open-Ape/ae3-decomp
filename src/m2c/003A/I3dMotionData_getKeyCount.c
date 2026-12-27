#include "common.h"

typedef struct {
    u16 pad[3];
    u16 val;
    int tail;
} Entry003A79E0;

typedef struct {
    u8 pad0[0x14];
    u16 count;
    u8 pad16[0x6];
    Entry003A79E0 *entries;
} Obj003A79E0;

s32 I3dMotionData_checkMagic(void *arg0);

/* Returns how many keys a track has, or 0xFFFF for a wrong file or index. */
s32 I3dMotionData_getKeyCount(Obj003A79E0 *obj, u16 idx)
{
    if (I3dMotionData_checkMagic(obj) != 0) return 0xFFFF;
    if (idx < obj->count) return obj->entries[idx].val;
    return 0xFFFF;
}
