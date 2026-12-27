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
struct Data {
    u8 pad[0x1C0];
    f32 f1C0;
    u8 pad1C4[0x21C - 0x1C4];
    f32 f21C;
    f32 f220;
    u8 pad224[0x258 - 0x224];
    s32 i258;
};
struct Owner { u8 pad[0x10]; Data *data; };

extern "C" int enemy_event_motion_Machine_dispatch(void *, int);

/* For stationary idle behavior, sets the sight angle and ranges and requests the idle motion. */
extern "C" int GroundBehavior_startStationaryIdle(GroundBehavior *self)
{
    *(bool *)&self->z5A4 = 0;
    Data *d = (*(Owner **)&self->actor)->data;
    f32 a = d->f21C * 0.0174532905f;
    bool b = d->i258 == 0;
    f32 c = d->f1C0;
    *(bool *)&self->on590 = b;
    self->z584 = d->f220;
    self->sweep = a;
    self->sweep_radius = c;
    self->z588 = 40.0f;
    enemy_event_motion_Machine_dispatch(&self->animation, 5);
    *(int *)&self->state_kind = 0;
    Params *params = *(Params **)&self->state_actor;
    Table *table = params->table;
    params->link->state = (u8 *)self + 0x3B8;
    void **out = (void **)(&self->state_item);
    *out = table->get(2);
    enemy_event_motion_Machine_dispatch(&self->animation, 4);
    return 0;
}
