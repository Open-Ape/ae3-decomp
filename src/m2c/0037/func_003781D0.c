#include "common.h"
#include "m2c_macros.h"

typedef struct Group Group;

void EntityStateMachine_change(Group *group, void *object);

void func_003781D0(void *owner, void *object)
{
    EntityStateMachine_change(M2C_FIELD(owner, Group **, 4), object);
}
