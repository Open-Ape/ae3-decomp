// AimTarget_destruct: complete-object destructor of the class whose vtable is at 0x006B3BA0; releases the member at 0x60.
#include "common.h"

extern "C" void EntityHandle_destruct(void *);

struct AimTarget {
    u8 pad004[0x5C];
    u8 member60;
    virtual void key();
    virtual ~AimTarget();
};

AimTarget::~AimTarget()
{
    EntityHandle_destruct(&member60);
}
