#include "common.h"

typedef struct {
    u8 pad[0xA0];
    u32 index;
} Item_00278BB0;

typedef struct {
    u8 pad[0xC];
    Item_00278BB0 **begin;
    Item_00278BB0 **end;
} S_00278BB0;

/* Gives every zone its number in the list. */
void SceneZonesImpl_numberZones(S_00278BB0 *p)
{
    u32 i = 0;
    u8 *e;

    goto test;
body:
    e = (u8 *)p->begin + i * 4;
    (*(Item_00278BB0 **)e)->index = i;
    i++;
test:
    if (i < (u32)(p->end - p->begin)) {
        goto body;
    }
}
