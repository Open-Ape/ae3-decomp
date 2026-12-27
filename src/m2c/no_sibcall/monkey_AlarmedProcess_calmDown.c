#include "common.h"

typedef struct {
    void *vt;
    char *actor;
    int pad[2];
    void *task;
    int pad2[3];
    f32 time;
} Action;

void *monkeyProcess_createCalmDown(void *);
int monkeyBody_seesFriend(void *);
extern f32 game_pictureTime;
int monkeyProcess_update(void *, int);

/* Last step after the flight: calms the monkey down and, after the first second, stops that early if it sees a friend. */
int monkey_AlarmedProcess_calmDown(Action *p, int arg)
{
    char *actor = p->actor;
    if (!p->task) {
        void *task = monkeyProcess_createCalmDown(actor);
        void *old = p->task;
        if (old)
            (*(void (***)(void *))old)[1](old);
        p->task = task;
        p->time = 1.0f;
    } else if (p->time > 0.0f) {
        p->time = p->time - game_pictureTime;
    } else if (monkeyBody_seesFriend(actor)) {
        arg |= 2;
    }
    return monkeyProcess_update(p->task, arg);
}
