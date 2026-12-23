// func_005B18F0: complete-object destructor of the class whose vtable is at 0x006B3BA0; releases the member at 0x60.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" void EntityHandle_destruct(void *);

struct C_006B3BA0 {
    u8 pad004[0x5C];
    u8 member60;
    virtual void key();
    virtual ~C_006B3BA0();
};

C_006B3BA0::~C_006B3BA0()
{
    EntityHandle_destruct(&member60);
}
