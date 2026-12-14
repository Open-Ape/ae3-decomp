// func_001F32D0 and func_001F3430: destructor of the scene class whose vtable is at 0x006AD8A0 (base-object and
// complete-object copies). Resets its scene handle, releases three handles, then its members and the base class.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" {
extern s32 func_0037052C(void *) throw();
extern void *func_003704E8(void *) throw();
extern void func_001F0268(void *) throw();
extern void func_0028EA44(void *) throw();
extern void func_00288530(int) throw();
extern void func_0025D738(void *, void *) throw();
extern void func_0025D618(void *) throw();
}

struct B_0025B844 { virtual void key(); virtual ~B_0025B844(); };
struct C_006AF408 : B_0025B844 { virtual void key(); virtual ~C_006AF408(); u8 pad004[0x234]; };
struct B_0028EA44 { virtual void key(); virtual ~B_0028EA44(); };
struct C_006AF968 : B_0028EA44 { virtual void key(); virtual ~C_006AF968() throw(); u8 pad004[0x504]; };

static inline void releaseHandle(void *const &h)
{
    if ((u8)func_0037052C(h)) {
        func_001F0268(func_003704E8(h));
    }
}

extern "C" {
extern void func_00362D14(void *, s32) throw();
extern void func_00362C1C(void *) throw();
}

struct B_00256CF8 { void *owned_buffer; virtual void key(); virtual ~B_00256CF8() throw(); u8 pad008[0x14]; };
struct B_001F7964 { ~B_001F7964() throw(); u8 pad000[0x1C]; };
struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct C_006AD8A0 : C_006AF408 {
    void *scene;
    C_006AF968 f23C;
    u8 pad744[0x14];
    B_00256CF8 f758;
    u8 pad774[0x64];
    B_001F7964 f7D8;
    B_00256CF8 f7F4;
    Entry entries[2];
    u8 pad848[0x58];
    void *handles[3];
    virtual void key();
    virtual ~C_006AD8A0();
};

C_006AD8A0::~C_006AD8A0()
{
    if ((u8)func_0037052C(scene)) {
        func_00362D14(scene, 0);
    }
    if ((u8)func_0037052C(scene)) {
        func_00362C1C(scene);
    }
    releaseHandle(handles[0]);
    releaseHandle(handles[1]);
    releaseHandle(handles[2]);
    func_0028EA44(&f23C);
    func_00288530(3);
    func_00288530(4);
    func_00288530(0x21);
}
