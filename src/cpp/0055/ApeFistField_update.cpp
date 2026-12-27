#include "common.h"

struct Name {
    s128 q[2];
    Name(const Name &o) { q[0] = o.q[0]; q[1] = o.q[1]; }
};
struct Owner {
    int fields[2];
    u8 state[16];
    void *target;
};

extern "C" {
extern Name D_007014A0, D_007014C0;
s32 TaskList_update(void *);
s32 createStageSceneAt(Name, Name);
void *LoadScreen_create(s32);
void ProcessList_begin(void *);
void ProcessList_update(void *);
void ProcessList_draw(void *);
void ProcessList_interact(void *);
void ProcessList_step(void *);
void ProcessList_end(void *);

/* Called in every picture: updates the minigame and runs all passes; when the minigame is over it returns the loading
 * screen for the travel station's minigame entrance. */
void *ApeFistField_update(Owner *self)
{
    if (!TaskList_update(self->target))
#ifdef VERSION_SCPS_15096
        return (void *)createStageSceneAt(D_007014C0, D_007014A0);
#else
        return LoadScreen_create(createStageSceneAt(D_007014A0, D_007014C0));
#endif
    ProcessList_begin(self->state);
    ProcessList_update(self->state);
    ProcessList_draw(self->state);
    ProcessList_interact(self->state);
    ProcessList_step(self->state);
    ProcessList_end(self->state);
    return 0;
}
}
