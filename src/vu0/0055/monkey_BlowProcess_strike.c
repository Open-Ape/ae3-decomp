#include "common.h"

/* The timer occupies 40 bytes at +0x70. Its first word indicates an active movement. */
typedef struct { int first, second; } State;
typedef struct { void *obj; int w[9]; } Timer;
typedef struct {
    void *vt;
    char *actor;
    State state;
    int pad10[2];
    char *param;
    u8 pad1C[4];
    s128 direction;
    u8 pad30[0x40];
    Timer timer;
} Action;
typedef float Vec __attribute__((vector_size(16)));
u8 Puppet_isOnScreen(void *, s32);
s128 senses_getTarget(void **);
void Puppet_setDirection(void *, s128);
Timer MonkeyMotion_construct(void *, void *, f32);
s32 MonkeyMotion_isOver(Timer *);

/* Second step of a blow: looks at the target and plays the attack motion to its end, without moving forward. */
int monkey_BlowProcess_strike(Action *p)
{
    Timer *timer = &p->timer;
    char *actor = p->actor;
    char *model = *(char **)(actor + 0x14);
    int result;
    if (!timer->obj) {
        if (!Puppet_isOnScreen(model, 0))
            return 2;
        Vec end = (Vec)senses_getTarget(*(void ***)(actor + 0x20));
        Vec start = *(Vec *)(model + 0x40);
        /* matching device: -mvu0-use-vf1-vf31 schedules the subtraction with all four lanes enabled. */
        Vec delta = __builtin_mips5900_vsub(15, end, start, end);
        Puppet_setDirection(model, (s128)delta);
        p->direction = *(s128 *)(model + 0x50);
        Timer t = MonkeyMotion_construct(model, p->param + 0x20, *(f32 *)(p->param + 0x80));
        *timer = t;
        result = 0;
    } else {
        result = MonkeyMotion_isOver(timer) ? 2 : 0;
    }
    return result;
}
