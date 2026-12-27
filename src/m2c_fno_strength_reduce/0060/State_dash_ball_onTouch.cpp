/* matching device: -fno-strength-reduce keeps the scaled indices in both loops. */
#include "common.h"

/* Field names follow the two owner checks and the indexed pointer writes. */
struct Links {
    void *owner;
    u32 count;
    void *items[32];
};

struct State_dash_ball {
    u8 pad[0x14];
    void *owner;
    u8 pad18[0x28];
    void **begin;
    void **end;
    u8 pad48[8];
    bool active;
};

struct Listener {
    Links *(**vt)(Listener *, u128);
};

extern "C" {
extern u128 D_0071BBC0; /* "iDashBall" */
s32 entity_existsAndIsPlayer(Listener *);
void dashBallPart_clear(Links *);

void State_dash_ball_onTouch(State_dash_ball *self, Listener *listener)
{
    if (!entity_existsAndIsPlayer(listener))
        return;
    Links *links = listener->vt[2](listener, D_0071BBC0);
    void *owner = self->owner;
    if (owner == links->owner) {
        links->owner = 0;
        links->count = 0;
        /* matching device: scale the index before adding the eight-byte header. */
        u32 i = 0;
        do {
            *(void **)((u8 *)links + (i << 2) + 8) = 0;
        } while (++i < 32);
    }
    dashBallPart_clear(links);
    void **items = links->items;
    /* Reload the source owner after clearing the list. */
    void *current = self->owner;
    links->owner = owner;
    items[links->count++] = current;
    u32 i = 0;
next:
    if (i < (u32)(self->end - self->begin))
        goto append;
    self->active = true;
    return;
append:
    items[links->count++] = *(void **)((u8 *)self->begin + (i++ << 2));
    goto next;
}
}
