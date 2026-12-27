#include "common.h"

/* Inferred from the 40-byte copy and the fields read by the timer check. */
typedef struct { void *obj; int w[9]; } Timer;
typedef struct { s128 a, b; } Name;
typedef struct { u8 pad[0x14]; void *model; } Actor;
typedef struct {
    void *vt;
    Actor *actor;
    Timer timer;
    int idx;
} Action;

extern const char *D_006B1478[];
Name Octaword_fromText(const char *);
Timer MonkeyMotion_construct(void *, Name *, f32);
s32 MonkeyMotion_isOver(void **);
void mgsStage_raiseAlert(int);
void MGSDispUI_showEnemySpeak(int);
s32 monkeyProcess_update(void **, int);

static inline int Bit(int v, int n)
{
    return (u8)((v >> n) & 1);
}

/* Plays the motions of the phone call one after the other, with the voice of the guard in the second; the last one
 * sets off the alarm of the stage. */
int monkey_MgsCallForHelpProcess_update(Action *p, int arg)
{
    Timer *timer;
    if ((arg & 1) || Bit(arg, 1))
        return 1;

    timer = &p->timer;
    if (!p->timer.obj) {
        Timer t;
        void *model = p->actor->model;
        Name n = Octaword_fromText(D_006B1478[p->idx]);
        t = MonkeyMotion_construct(model, &n, 1.0f);
        *timer = t;
        if (!D_006B1478[p->idx + 1])
            mgsStage_raiseAlert(2);
        if (p->idx == 1) {
            MGSDispUI_showEnemySpeak(2);
            return 0;
        }
waiting:
        return 0;
    }
    if (!MonkeyMotion_isOver(&timer->obj))
        goto waiting;

    p->idx++;
    if (!D_006B1478[p->idx])
        return 2;
    p->timer.obj = 0;
    return monkeyProcess_update(&p->vt, arg);
}
