/* matching device: -O2 -G0 -fno-schedule-insns keeps the flag reset between the saves and loads. */
#include "common.h"
#include "game/enemies/GroundGenerator.h"

/* Types are inferred from the field offsets and the count check. */
typedef struct { u8 pad[8]; s32 value; } Entry;
typedef struct { u8 pad[0x38]; Entry *entry; s32 count; } List;
typedef struct { u8 pad[0x60]; f32 value; } Source;

void Puppet_play(void *, s32, s32, s32);

/* Resets the sight sensor, selects the idle motion and starts a five-second countdown on entering Idle. */
s32 GroundGenerator_enterIdle(GroundGenerator *p)
{
    s32 limit = 2;
    f32 zero = 0.0f;
    List *list;
    s32 value;

    p->unknown_854 = 0;
    list = p->first;
    f32 x = ((Source *)p->source)->value;
    p->unknown_834 = zero;
    p->unknown_83C = x;
    p->unknown_838 = 40.0f;
    p->state = zero;
    p->unknown_840 = 0;

    if (limit < list->count) {
        value = list->entry->value;
    } else {
        value = 0;
    }
    Puppet_play(p->resource, value, 0, 0);
    p->timer = 5.0f;
    return 0;
}
