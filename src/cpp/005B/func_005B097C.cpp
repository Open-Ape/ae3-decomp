// func_005B097C, func_005B09E8, func_005B195C, func_005B30C0: complete-object destructors of four classes derived
// from the class whose vtable is at 0x006B3BA0. Each inlines the base destructor, which releases the member at 0x60.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" void EntityHandle_destruct(void *);

struct C_006B3BA0 {
    u8 pad004[0x5C];
    u8 member60;
    virtual void key();
    virtual ~C_006B3BA0() { EntityHandle_destruct(&member60); }
};

struct C_006B3B30 : C_006B3BA0 { virtual void key(); virtual ~C_006B3B30(); };
struct C_006B3AF8 : C_006B3BA0 { virtual void key(); virtual ~C_006B3AF8(); };
struct C_006B3B68 : C_006B3BA0 { virtual void key(); virtual ~C_006B3B68(); };
struct C_006B3DA0 : C_006B3BA0 { virtual void key(); virtual ~C_006B3DA0(); };

C_006B3B30::~C_006B3B30() {}
C_006B3AF8::~C_006B3AF8() {}
C_006B3B68::~C_006B3B68() {}
C_006B3DA0::~C_006B3DA0() {}
