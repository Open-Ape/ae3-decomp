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
extern s32 D_006B0F60;
extern Pair D_00705500;
extern Pair D_00705508;

Entry *func_0030D2B4(void *arg, u8 flag)
{
    Entry *obj = _Znwj(sizeof(Entry));
    /* A zero-initialised local pair is cleared with one doubleword store. */
    Pair tmp = {0, 0};
    /* matching device: retail's frame has room for three pairs (two more temporaries of the original). */
    Pair pad[2];
    Pair *dst;

    obj->vt = &D_006B0F60;
    obj->arg = arg;
    obj->a = 0;
    obj->p.x = tmp.x;
    obj->b = 0;
    obj->p.y = tmp.y;
#ifndef VERSION_SCPS_15096
    obj->c = 0;
#endif
    dst = &obj->p;
    if (flag) tmp = D_00705500;
    else tmp = D_00705508;
    *dst = tmp;
    return obj;
}
