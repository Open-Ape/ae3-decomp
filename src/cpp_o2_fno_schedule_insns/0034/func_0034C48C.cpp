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
void func_0034C9A8(Object *, Owner *);
extern u8 D_006B3A18[];
}

extern "C" Object *func_0034C48C(Owner *owner, int value)
{
    Object *object = (Object *)_Znwj(0x1A0);
    func_0034C9A8(object, owner);
    object->table = D_006B3A18;
    bool flag = owner->flag;
    object->flag = flag;
    object->value = value;
    return object;
}
