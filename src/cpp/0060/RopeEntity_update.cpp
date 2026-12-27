#include "game/entity/RopeEntity.h"

typedef simd::Octaword Name;

extern "C" {
extern RopeEntity *D_006999F0;
extern f32 game_pictureTime;
extern const char D_0071C2F0[];
void rope_isPlayerHipDropping(RopeEntity *);
void Timer_advance(f32 *, f32);
void EntityStateMachine_update(void *);
void RopeEntitySegment_update(void *);
void Octaword_fromText(Name *, const char *);
s32 MessagePipe_take(void *, const Name *);
void Entity_kill(Entity *);

void RopeEntity_update(RopeEntity *self)
{
    Name key;
    u32 i = 0;
    ++self->frames;
    rope_isPlayerHipDropping(self);
    self->wasAround = self->playerAround;
    Timer_advance(&self->touchTime, 1.0f);
    EntityStateMachine_update(self->states);
next:
    if (i < (u32)(self->segments.end - self->segments.begin))
        goto update;
    Octaword_fromText(&key, D_0071C2F0);
    if (MessagePipe_take(self->messages, &key)) {
        self->trigger.on = false;
        self->ending = true;
        self->trigger.fixed = true;
        D_006999F0 = D_006999F0 == self ? 0 : D_006999F0;
    }
    if (self->ending) {
        self->endTime += game_pictureTime;
        if (self->endTime > 1.0f)
            Entity_kill(self);
    }
    return;
update:
    RopeEntitySegment **item = self->segments.begin + i;
    ++i;
    RopeEntitySegment_update(*item);
    goto next;
}
}
