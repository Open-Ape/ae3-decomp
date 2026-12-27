/* matching device: -O2 -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

struct Owner { u8 pad[0x851]; bool flag; };
struct Object {
    void *table;
    u8 gap[0x148];
    int value;
    u8 gap150[0x48];
    bool flag;
};
extern "C" {
void *_Znwj(unsigned);
void CatchAction_construct_base(Object *, Owner *);
extern u8 SimpleCatch_vtable[];
}

/* Creates a direct catch without a separate swing and remembers whether to return to swimming afterward. */
extern "C" Object *SimpleCatch_create(Owner *owner, int value)
{
    Object *object = (Object *)_Znwj(0x1A0);
    CatchAction_construct_base(object, owner);
    object->table = SimpleCatch_vtable;
    bool flag = owner->flag;
    object->flag = flag;
    object->value = value;
    return object;
}
