#include "common.h"
#include "m2c_macros.h"

typedef struct Group Group;

void func_00378820(Group *group, void *object);

void func_003781D0(void *owner, void *object)
{
    func_00378820(M2C_FIELD(owner, Group **, 4), object);
}
