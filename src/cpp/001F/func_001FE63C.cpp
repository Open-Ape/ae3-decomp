// func_001FE63C and func_001FE74C: destructor of the scene class whose vtable is at 0x006AD8D0 (base-object and
// complete-object copies). Releases its handles (one single, two tables of 31), then its members and the base
// class. (placeholder class names; see tools/cpp_dtors.py)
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

struct B_00256CF8 { void *owned_buffer; virtual void key(); virtual ~B_00256CF8() throw(); u8 pad008[0x14]; };
struct B_001F7964 { ~B_001F7964() throw(); u8 pad000[0x1C]; };

struct C_006AD8D0 : C_006AF408 {
    u8 pad238[0xB70];
    C_006AF968 fDA8;
    u8 pad12B0[0x10];
    B_001F7964 f12C0;
    void *handle;
    u8 pad12E0[4];
    B_00256CF8 f12E4;
    B_00256CF8 f1300;
    void *handles131C[31];
    void *handles1398[31];
    u8 pad1414[0x11C];
    B_001F7964 f1530;
    virtual void key();
    virtual ~C_006AD8D0();
};

C_006AD8D0::~C_006AD8D0()
{
    releaseHandle(handle);
    for (s32 i = 0; i < 31; i++) {
        releaseHandle(handles131C[i]);
        releaseHandle(handles1398[i]);
    }
    func_0028EA44(&fDA8);
    func_00288530(3);
    func_00288530(4);
    func_00288530(0x21);
}
