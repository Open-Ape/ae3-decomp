#include "common.h"
#include "game/entity/AttrVolSwitchEntity.h"

void Timer_set(void *, f32);
extern char AttrVolSwitchVolumeSource_vtable[];

typedef struct {
    void *vt;
    AttrVolSwitchEntity *owner;
    _Bool active;
    u8 pad9[7];
    s128 a0;
    s128 b0;
    s128 a1;
    s128 b1;
    s128 a2;
    s128 b2;
    u8 timer[4];
} Obj;

/* Makes the part that enters the volume into the collision: begins with the box of the object and time 0. */
void AttrVolSwitchVolumeSource_construct(Obj *self, AttrVolSwitchEntity *owner)
{
    s128 *p;
    self->vt = AttrVolSwitchVolumeSource_vtable;
    Timer_set(self->timer, 0.0f);
    p = owner->now;
    self->owner = owner;
    self->active = 0;
    {
        s128 a = p[0];
        s128 b;
        self->a2 = a;
        self->a1 = a;
        self->a0 = a;
        b = p[2];
        self->b2 = b;
        self->b1 = b;
        self->b0 = b;
    }
}
