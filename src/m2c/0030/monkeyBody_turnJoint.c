#include "common.h"

typedef struct { u128 a, b; } Name;
/* The 80-byte stride includes a 16-byte aligned matrix after the ID. */
typedef struct { s32 id; s128 v[4]; } Item;
typedef struct { u8 pad[0x14]; Item *next, *limit; } List;
typedef struct Actor Actor;
s32 Puppet_findNode(Actor *, const Name *, s32);
s32 vector_insert_JointTurn(void *, Item *, Item *);

void monkeyBody_turnJoint(u8 *self, const Name *name, const s128 *values)
{
    Item tmp;
    List *list = *(List **)self;
    s32 mode = 0;
    Actor *actor = *(Actor **)(self + 0x14);
    tmp.id = Puppet_findNode(actor, name, mode);
    s128 v0 = values[0];
    /* matching device: keep the two middle rows in t7 and t6 through the copy. */
    register s128 v1 asm("t7") = values[1];
    register s128 v2 asm("t6") = values[2];
    s128 v3 = values[3];
    tmp.v[0] = v0;
    tmp.v[2] = v2;
    tmp.v[1] = v1;
    tmp.v[3] = v3;
    Item *next = list->next;
    if (next != list->limit) {
        if (next)
            *next = tmp;
        list->next = next + 1;
    } else {
        vector_insert_JointTurn((u8 *)list + 0x10, next, &tmp);
    }
}
