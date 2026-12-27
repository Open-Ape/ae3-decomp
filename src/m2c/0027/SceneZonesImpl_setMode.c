#include "common.h"

typedef struct {
    u8 pad[0x70];
    s32 value;
} Item_00278E20;

typedef struct {
    u8 pad[0xC];
    Item_00278E20 **items;
} S_00278E20;

s32 SceneZonesImpl_findIndex(S_00278E20 *p, s32 key);

/* Sets the mode of the zone with a name; in mode 2 its state no longer falls back to 0 each frame. Returns 0 if there
 * is no such zone. */
s32 SceneZonesImpl_setMode(S_00278E20 *p, s32 key, s32 value)
{
    s32 i = SceneZonesImpl_findIndex(p, key);
    s32 r;

    if (i >= 0) {
        u8 *e = (u8 *)p->items + i * 4;
        (*(Item_00278E20 **)e)->value = value;
        r = 1;
    } else {
        r = 0;
    }
    return r;
}
