#include "common.h"

typedef struct { s32 x, y; } Pair;
/* Member names and types are guesses. The field at 0x10 is not an int: its clear does not wait for the loads of
   the pair (a pointer or a float gives the same code). */
#ifdef VERSION_SCPS_15096
typedef struct { void *vt; void *arg; Pair p; void *a; s32 b; } Entry;
#else
typedef struct { void *vt; void *arg; Pair p; void *a; s32 b; s32 c; } Entry;
#endif
void *_Znwj(u32);
extern s32 monkey_PickUpGadgetProcess_vtable;
extern Pair monkey_PickUpGadgetProcess_Step_GoToGadget;
extern Pair D_00705508;

/* Creates the process in which a monkey fetches the gadget the player has dropped; the flag skips the moment in which
 * it notices it. */
Entry *monkeyProcess_createPickUpGadget(void *arg, u8 flag)
{
    Entry *obj = _Znwj(sizeof(Entry));
    /* A zero-initialised local pair is cleared with one doubleword store. */
    Pair tmp = {0, 0};
    /* matching device: retail's frame has room for three pairs (two more temporaries of the original). */
    Pair pad[2];
    Pair *dst;

    obj->vt = &monkey_PickUpGadgetProcess_vtable;
    obj->arg = arg;
    obj->a = 0;
    obj->p.x = tmp.x;
    obj->b = 0;
    obj->p.y = tmp.y;
#ifndef VERSION_SCPS_15096
    obj->c = 0;
#endif
    dst = &obj->p;
    if (flag) tmp = monkey_PickUpGadgetProcess_Step_GoToGadget;
    else tmp = D_00705508;
    *dst = tmp;
    return obj;
}
