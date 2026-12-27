#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    void *task;
    int pad;
    int arg;
} Action;

void *monkeyProcess_createNormal(void *, int, int, int, int);
void stageCommand_clearStage(int);
int monkeyProcess_update(void *, int);

/* Lets the Ocelot monkey behave like a normal one each frame; the stage is cleared as soon as its stamina is gone. */
int monkey_MgsOcelotProcess_update(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createNormal(actor, p->arg, 0, 0, 0);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
    }
    if (*(f32 *)(actor + 0x44) <= 0.0f)
        stageCommand_clearStage(1);
    return monkeyProcess_update(p->task, arg);
}
