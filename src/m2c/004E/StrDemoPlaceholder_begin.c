#include "common.h"

void EntityKinds_constructFromFour(void *, s32, s32, s32, s32);
void entities_setRunningKinds(s32);
void screenFade_fromLast(f32);

typedef struct {
    u8 pad[0x34];
    s32 f34;
} Object;

/* Starts the placeholder of a missing real-time demo: stops most objects and fades the picture in. */
void StrDemoPlaceholder_begin(Object *self)
{
    s32 handle[4];
    self->f34 = 0;
    EntityKinds_constructFromFour(handle, 1, 5, 0, 0);
    entities_setRunningKinds(handle[0]);
    screenFade_fromLast(0.2f);
}
