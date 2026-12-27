#include "common.h"
#include "name_compare.h"

/* The action, its current input and the two-word state are inferred from field use. */
typedef struct { s128 a, b; } Name;
typedef struct { s32 first, second; } State;
typedef struct { u8 pad[0x40]; s128 position; } Body;
typedef struct { u8 pad[0x14]; Body *body; u8 gap[8]; void **object; u8 gap2[0x18]; u8 flag; } Actor;
typedef struct { u8 pad[0x40]; Name *name; s32 active; u8 gap[0x10]; u32 flags; } Input;
typedef struct { void *vt; Actor *actor; State state; u8 pad[0x10]; Input *input; } Action;

void *pathSequence_findFarthestNext(void *, s128);
void *pathSequence_findShelterNext(void *, s128);
void senses_setHides(void **, s32);
s32 monkeyProcess_update(void **, s32);

extern const Name D_00708320;
extern const Name D_00708340;
extern const Name D_00708360;
extern const Name D_00708390;
extern const Name D_007083C0;
extern const Name D_007083F0;
extern const Name D_00708420;
extern const Name D_00708450;
extern const Name D_00708480;
extern const Name D_007084B0;
extern const Name D_007084E0;
extern const Name D_00708510;
extern const Name D_00708540;
extern const Name D_00708570;
extern const Name D_007085A0;
extern const State monkey_RouteProcess_Step_GoToPoint;
extern const State monkey_RouteProcess_Step_JumpToPoint;
extern const State D_007083B0;
extern const State D_007083E0;
extern const State D_00708410;
extern const State D_00708440;
extern const State D_00708470;
extern const State D_007084A0;
extern const State D_007084D0;
extern const State D_00708500;
extern const State D_00708530;
extern const State D_00708560;
extern const State D_00708590;
extern const State D_007085C0;
extern const State monkey_RouteProcess_Step_ChooseNextPoint;

static inline u8 sameLongName(const Name *lhs, const Name *rhs)
{
    return sameNameAsm4(lhs->a, rhs->a) && sameNameAsm4(lhs->b, rhs->b);
}

/* Both state temporaries survive the assignment. The two input constructors
 * use opposite orders for their local copies. */
#define SET_STATE(value, src, dst)                     \
    do {                                               \
        temp.src = (value);                            \
        self->state.first = temp.src.first;            \
        temp.dst.first = temp.src.first;               \
        self->state.second = temp.src.second;          \
        temp.dst.second = temp.src.second;             \
    } while (0)

#define SELECT_STATE(index, key, stateValue)           \
    do {                                               \
        temp.keys[index] = (key);                      \
        if (sameLongName(name, &temp.keys[index])) {       \
            SET_STATE(stateValue, copy, next);         \
            if (input->flags & 4)                      \
                senses_setHides(actor->object, 1);       \
            return monkeyProcess_update((void **)self, arg);  \
        }                                              \
    } while (0)

/* Step of a route that starts what the point asks for: a special action by its name, playing its motions, or going on
 * to the next point. */
s32 monkey_RouteProcess_chooseAction(Action *self, s32 arg)
{
    struct {
        Name key0;
        State copy;
        s32 pad[2];
        State next;
        s32 pad2[2];
        Name keys[14];
    } temp;
    Input *input = self->input;
    Actor *actor = self->actor;

    if (input->active) {
        Name *name = input->name;
        s128 first = D_00708320.a;
        /* matching device: keep the second half of the first name in t6. */
        register s128 second asm("t6") = D_00708320.b;
        /* matching device: finish both loads before copying the first name. */
        __asm__("" : "+r"(first), "+r"(second));
        temp.key0.a = first;
        temp.key0.b = second;
        if (sameLongName(name, &temp.key0)) {
            self->input = pathSequence_findFarthestNext(input, actor->body->position);
            SET_STATE(monkey_RouteProcess_Step_GoToPoint, copy, next);
            return monkeyProcess_update((void **)self, arg);
        }

        temp.keys[0] = D_00708340;
        if (sameLongName(name, &temp.keys[0])) {
            self->input = pathSequence_findShelterNext(input, actor->body->position);
            SET_STATE(monkey_RouteProcess_Step_GoToPoint, next, copy);
            return monkeyProcess_update((void **)self, arg);
        }

        SELECT_STATE(1, D_00708360, monkey_RouteProcess_Step_JumpToPoint);
        SELECT_STATE(2, D_00708390, D_007083B0);
        SELECT_STATE(3, D_007083C0, D_007083E0);
        SELECT_STATE(4, D_007083F0, D_00708410);
        SELECT_STATE(5, D_00708420, D_00708440);
        SELECT_STATE(6, D_00708450, D_00708470);
        SELECT_STATE(7, D_00708480, D_007084A0);
        SELECT_STATE(8, D_007084B0, D_007084D0);
        SELECT_STATE(9, D_007084E0, D_00708500);
        SELECT_STATE(10, D_00708510, D_00708530);
        SELECT_STATE(11, D_00708540, D_00708560);
        SELECT_STATE(12, D_00708570, D_00708590);

        temp.keys[13] = D_007085A0;
        if (sameLongName(name, &temp.keys[13])) {
            actor->flag = 1;
            return 0;
        }
        SET_STATE(D_007085C0, copy, next);
        if (input->flags & 4)
            senses_setHides(actor->object, 1);
    } else {
        SET_STATE(monkey_RouteProcess_Step_ChooseNextPoint, copy, next);
    }
    return monkeyProcess_update((void **)self, arg);
}
