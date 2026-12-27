#include "common.h"
#include "m2c_macros.h"

typedef struct Group Group;

void EntityStateMachine_change(Group *group, void *object);

/* A running state calls this to hand over to a new state; its own time ends with it. */
void EntityState_changeTo(void *owner, void *object)
{
    EntityStateMachine_change(M2C_FIELD(owner, Group **, 4), object);
}
