#include "common.h"
#include "game/enemies/GroundBehavior.h"

struct Table {
    u8 pad[0x38];
    void **entries;
    int size;
    void *get(int i) const { return i < size ? entries[i] : 0; }
};
struct Link {
    u8 pad[0x10];
    void *state;
};
struct Params {
    u8 pad[0x14];
    Link *link;
    Table *table;
};

extern "C" int enemy_event_motion_Machine_dispatch(void *, int);

/* Marks the enemy as leaving and requests the departure motion with death as its follow-up event. */
extern "C" int GroundBehavior_enterLeave(GroundBehavior *self)
{
    (*(u8 **)&self->actor)[0x60] = 1;
    enemy_event_motion_Machine_dispatch(&self->animation, 5);
    *(int *)&self->state_kind = 6;
    Params *params = *(Params **)&self->state_actor;
    Table *table = params->table;
    params->link->state = (u8 *)self + 0x3B8;
    void **out = (void **)(&self->state_item);
    *out = table->get(17);
    enemy_event_motion_Machine_dispatch(&self->animation, 4);
    return 0;
}
