#include "common.h"

/* Field and callback names are inferred from transitions into and out of range 1. */
typedef struct State State;
typedef struct Receiver Receiver;
typedef struct Source Source;
typedef struct Target Target;
typedef struct {
    s32 (*enter)(Receiver *, State *);
    s32 (*leave)(Receiver *, State *);
} Events;
typedef struct {
    void *unknown;
    s32 (*test)(Target *, s128);
} Tests;
typedef struct {
    void *unknown[2];
    Target *(*get)(Source *, s128);
} Lookup;

struct Receiver { Events *events; };
struct Source {
    Lookup *lookup;
    u8 pad[0x48];
    u32 status;
};
struct Target {
    Tests *tests;
    f32 distance;
};
struct State {
    u8 pad[8];
    Target *target;
    s32 previous;
    Receiver *receiver;
};

extern s32 EntityHandle_isValid(void *);
extern Source *func_0020B468(void *);
extern Source *func_0032D214(void);
extern void *EntityHandle_assign(void *, void *);
extern s128 D_006CF210;
extern f32 D_0070C5B8;

/* matching device: repeat the distance tests after calls that can change the target. */
static inline s32 range(Target *target)
{
    f32 distance = target->distance;
    if (distance >= 0.0f)
        return distance < D_0070C5B8 ? 1 : 2;
    return 0;
}

/* matching device: test the unsigned status before fetching another source. */
static inline u8 valid(Source *source)
{
    return source->status < 2;
}

void func_0017FEA0(State *s, const s128 *position)
{
    if (!EntityHandle_isValid(s) || !valid(func_0020B468(s))) {
        Source *source = func_0032D214();
        if (source) {
            s->target = source->lookup->get(source, D_006CF210);
        } else {
            s->target = NULL;
            if (s->previous == 1) {
                if (s->receiver)
                    s->receiver->events->leave(s->receiver, s);
                s->previous = 0;
            }
        }
        EntityHandle_assign(s, source);
    }

    if (s->target) {
        s32 *previous = &s->previous;
        if (*previous != range(s->target)) {
            if (s->previous == 1 && (range(s->target) == 0 || range(s->target) == 2)) {
                if (s->receiver)
                    s->receiver->events->leave(s->receiver, s);
            }
            if (!(u8)s->target->tests->test(s->target, *position)) {
                s->previous = 0;
            } else {
                if (s->previous == 0 && range(s->target) == 1 && s->receiver &&
                    !s->receiver->events->enter(s->receiver, s))
                    return;
                *previous = range(s->target);
            }
        }
    }
}
