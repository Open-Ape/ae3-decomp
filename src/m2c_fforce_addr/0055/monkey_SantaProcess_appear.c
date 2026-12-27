/* matching device: -Os -G0 -fforce-addr preserves instruction ordering and register allocation. */
#include "common.h"

typedef struct { int first, second; } State;
typedef struct {
    void *vt;
    char *actor;
    State state;
    char pad[0x60];
    u128 pos;
    u128 dir;
    char name[0x20];
    f32 limit;
    f32 time;
} Action;

extern const State D_007052D8;
extern f32 game_pictureTime;
int Puppet_setMotion(void *, void *, int, int, f32);
void Puppet_applyMotions(void *);
f32 Puppet_getMotionLength(void *, int, int);
void Puppet_setPosition(void *, u128 *);
void Puppet_setDirection(void *, u128);
int monkeyProcess_update(void *, int);

/* First step on the first visit: plays the given motion at the mark of the appearance until its time in seconds is over. */
int monkey_SantaProcess_appear(Action *p, int arg)
{
    p->time += game_pictureTime;
    if (p->time < p->limit) {
        void *obj = *(void **)(p->actor + 0x14);
        if (Puppet_setMotion(obj, p->name, 0, 0, 0.0f))
            Puppet_applyMotions(obj);
        Puppet_getMotionLength(obj, 0, 0);
        {
            u128 pos = p->pos;
            Puppet_setPosition(obj, &pos);
        }
        Puppet_setDirection(obj, p->dir);
        return 0;
    } else {
        State next, copy;
        next = D_007052D8;
        /* matching device: keep this store at the field update. */
        *(volatile __typeof__(p->state.first) *)&(p->state.first) = next.first;
        copy.first = next.first;
        p->state.second = next.second;
        copy.second = next.second;
        return monkeyProcess_update(p, arg);
    }
}
