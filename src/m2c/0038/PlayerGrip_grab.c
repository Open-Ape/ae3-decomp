#include "common.h"

typedef struct {
    u8 state;
    u8 pad[0x93];
    u8 f94;
} State;

typedef struct Object Object;
struct Object {
    void (**vt)(Object *);
    State *state;
};

/* Notes that the player now hangs on the target that was found; no effect if he hangs already. */
void PlayerGrip_grab(Object *self)
{
    State *s = self->state;
    if (s->state != 1) {
        void (**vt)(Object *) = self->vt;
        s->state = 1;
        s->f94 = 0;
        (*vt)(self);
    }
}

