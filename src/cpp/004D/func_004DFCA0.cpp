// func_004DFCA0: destructor of the scene class whose vtable is at 0x006ADEC0. Deletes its child object and four
// items, releases a handle, then the member at 0x238 and the base class.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" {
extern s32 func_0037052C(void *) throw();
extern void func_003622A8(void *, s32) throw();
extern void func_0028EA44(void *) throw();
extern void func_00288530(int) throw();
}

struct B_0025B844 { virtual void key(); virtual ~B_0025B844(); };
struct C_006AF408 : B_0025B844 { virtual void key(); virtual ~C_006AF408(); u8 pad004[0x234]; };
struct B_0028EA44 { virtual ~B_0028EA44(); };
struct C_006AF968 : B_0028EA44 { virtual ~C_006AF968() throw(); u8 pad004[0x504]; };
struct B_00275BC4 { ~B_00275BC4() throw(); };
struct Child { virtual ~Child() throw(); };

struct C_006ADEC0 : C_006AF408 {
    C_006AF968 f238;
    u8 pad740[0x70];
    B_00275BC4 *items[4];
    u8 pad7C0[0x70];
    Child *child;
    u8 pad834[0x18];
    void *handle;
    virtual void key();
    virtual ~C_006ADEC0();
};

C_006ADEC0::~C_006ADEC0()
{
    delete child;
    for (s32 i = 0; i < 4; i++) {
        delete items[i];
    }
    if ((u8)func_0037052C(handle)) {
        func_003622A8(handle, 1);
    }
    func_0028EA44(&f238);
    func_00288530(0x20);
    func_00288530(3);
}
