/* Field names are inferred from access offsets and use. */
/* matching device: -Os -G0 -fforce-addr -fno-strict-aliasing for instruction order and register allocation. */
#include "common.h"
#include "name_compare.h"
#include "game/entity/parts.h"
struct Key {
    s128 a, b;
    bool nonempty() const { return !empty(); }
    bool empty() const { return emptyName(a) && emptyName(b); }
};
struct Entry;
struct Actor {
    u8 pad[0x200];
    Key key;
    u8 gap[0x240];
    Entity *item;
    u8 gap464[16];
    bool active;
    u8 status;
    u8 gap476[0x1CE];
    s32 value;
};
struct AttrVolSwitch_VStop { u8 pad[0x14]; Actor *actor; u8 gap[0x2C]; s32 saved; };
extern "C" {
Entry *entities_findByName(const Key *);
void *EntityHandle_assign(void *, void *);
s32 EntityHandle_isValid(void *);
extern s128 D_007158D0; /* "Trigger" */
}

extern "C" void AttrVolSwitch_VStop_onFirstUpdate(AttrVolSwitch_VStop *self)
{
    Actor *actor = self->actor;
    if (!actor->active) {
        s32 val = actor->value;
        bool on = true;
        /* matching device: delay the flag store until val is available. */
        __asm__("" : "+r"(on) : "r"(val));
        actor->active = on;
        self->saved = val;
        /* matching device: keep the two zeroed key halves on the stack. */
        Key zero;
        zero.a = zero.b = 0;
        if (actor->key.nonempty())
            EntityHandle_assign(&self->actor->item, entities_findByName(&actor->key));
        if (EntityHandle_isValid(&self->actor->item)) {
            Entity *item = self->actor->item;
            TriggerPart *trigger = (TriggerPart *)item->query(D_007158D0);
            self->actor->status = trigger->on;
        }
    }
}
