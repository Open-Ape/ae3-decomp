#include "common.h"

typedef struct { int first, second; } State;
typedef struct { void *obj; int w[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct {
    void *vt;
    char *actor;
    State state;
    int pad10[2];
    char *param;
    Timer timer;
    _Bool done;
} Action44;

typedef float Vec __attribute__((vector_size(16)));

extern const State monkey_NetProcess_Step_Caught;
extern const Name D_00704B90;
u8 Puppet_isOnScreen(void *, s32);
s128 senses_getTarget(void **);
void Puppet_setDirection(void *, s128);
Timer MonkeyMotion_construct(void *, void *, f32);
s32 sound_play(Name *);
s32 MonkeyMotion_isOver(Timer *);
s32 monkeyProcess_update(void **, int);

/* Second step of a net attack: swings the net with a shout; ends after it, or goes on with a small scene if the player
 * was caught. */
int monkey_NetProcess_swing(Action44 *p, int arg)
{
    char *actor = p->actor;
    Timer *timer = &p->timer;
    char *model = *(char **)(actor + 0x14);
    if (!p->timer.obj) {
        if (!Puppet_isOnScreen(model, 0))
            return 2;
        {
            Vec end = (Vec)senses_getTarget(*(void ***)(actor + 0x20));
            Vec start = *(Vec *)(model + 0x40);
            Vec delta = __builtin_mips5900_vsub(15, end, start, end);
            Puppet_setDirection(model, (s128)delta);
        }
        {
            Timer t = MonkeyMotion_construct(model, p->param + 0x20, *(f32 *)(p->param + 0x80));
            *timer = t;
        }
        {
            Name n = D_00704B90;
            sound_play(&n);
        }
        return 0;
    } else {
        if (!MonkeyMotion_isOver(timer))
            return 0;
        if (p->done) {
            State copy, next;
            p->timer.obj = 0;
            next = monkey_NetProcess_Step_Caught;
            p->state.first = next.first;
            copy.first = next.first;
            p->state.second = next.second;
            copy.second = next.second;
            return monkeyProcess_update((void **)p, arg);
        }
        return 2;
    }
}
