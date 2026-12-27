#include "common.h"
#include "game/enemies/enemy_Thief.h"

struct Vec_00192828 {
    u128 q;
    Vec_00192828(u128 v) : q(v) {}
    Vec_00192828(const Vec_00192828 &o) : q(o.q) {}
};
struct Body_00192828 {
    u8 pad0[0x40];
    Vec_00192828 pos;
    Vec_00192828 rot;
};
struct Sub_00192828 {
    u8 pad[0x1];
};

extern "C" u8 preference_enemy_debug;
extern "C" u8 preference_hideAll;
extern "C" u128 entity_getNearestTargetPoint(void *, u128);
extern "C" void SightSensor_update(Sub_00192828 *, Vec_00192828, Vec_00192828, Vec_00192828);

/* Tracks the player's nearest target point and updates the reach sensor while approaching. */
extern "C" s32 enemy_Thief_updateApproach(enemy_Thief *self)
{
    Sub_00192828 *sub = (Sub_00192828 *)&self->angle;
    self->hit = entity_getNearestTargetPoint(self->source, ((Body_00192828 *)self->body)->pos.q);
    bool flag = false;
    if (preference_enemy_debug) {
        flag = !preference_hideAll;
    }
    self->state_a = flag;
    void *h = self->source;
    self->state_b = true;
    SightSensor_update(sub, ((Body_00192828 *)self->body)->pos, ((Body_00192828 *)self->body)->rot,
                  Vec_00192828(entity_getNearestTargetPoint(h, ((Body_00192828 *)self->body)->pos.q)));
    return 0;
}
