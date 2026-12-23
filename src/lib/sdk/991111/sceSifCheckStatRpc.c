#include "common.h"

typedef struct {
    s32 pad0[4];
    s32 flags;  /* 0x10 */
    s32 pad14;
    s32 id;     /* 0x18 */
} Entry;

typedef struct {
    Entry *entry;
    s32 id;
} Handle;

s32 sceSifCheckStatRpc(Handle *h)
{
    Entry *e = h->entry;

    if (e == 0 || h->id != e->id || !(e->flags & 1)) {
        return 0;
    }
    return 1;
}
