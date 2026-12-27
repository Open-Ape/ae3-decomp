#include "common.h"
#include "motion_time.h"

/* The object of BusterEntity_update. Layouts are inferred from both functions. */
typedef struct {
    u8 pad[0x30];
    f32 time;
} Motion;
typedef struct {
    u8 pad[0x148];
    Motion *motion;
} Node;
typedef struct {
    u8 pad[8];
    Node *node;
} Handle;
typedef struct {
    u8 pad[0x5C];
    Handle *handle;
    u8 pad60[0xC];
    f32 remaining, rate, amount;
    u8 pad78[0x8C];
    f32 time;
    s32 field108;
    _Bool stopped, fading;
    u8 field10E;
    s32 countdown;
} State;

void Entity_kill(State *);
extern State *D_00697C34;

/* Removes the thrown net immediately or prevents further catches while the net fades or finishes its countdown. */
void BusterEntity_stop(s32 arg0, u8 now)
{
    State *self = D_00697C34;
    if (self) {
        if (now) {
            Entity_kill(self);
        } else {
            if (self->countdown <= 0 && !self->fading) {
                self->fading = 1;
                if (self->time > 0.2f)
                    self->time = 0.2f;
                self->handle->node->motion->time = motionTime(44.0f);
                self->remaining = self->time;
                self->rate = 4.0f;
                self->amount = 2.0f;
            }
            D_00697C34->field10E = 1;
        }
    }
}
