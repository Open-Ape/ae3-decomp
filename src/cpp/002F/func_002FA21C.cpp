// func_002FA21C and func_002FA35C: destructor of the scene class whose vtable is at 0x006B09C0 (base-object and
// complete-object copies). Releases its handles (one single, one 3x3 table), then its members and the base class.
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
extern void func_002578F0(void *) throw();
}

struct C_006AF3D8 { virtual ~C_006AF3D8() throw(); u8 pad004[0xBC]; };
struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct C_006B09C0 : C_006AF408 {
    C_006AF968 f238;
    u8 pad740[0x20];
    void *handle;
    u8 pad764[0xC];
    C_006AF3D8 f770;
    Entry entries[3];
    void *handles[3][3];
    virtual void key();
    virtual ~C_006B09C0();
};

C_006B09C0::~C_006B09C0()
{
    releaseHandle(handle);
    for (s32 row = 0; row < 3; row++) {
        for (s32 column = 0; column < 3; column++) {
            releaseHandle(handles[row][column]);
        }
    }
    func_002578F0(&f770);
    func_0028EA44(&f238);
    func_00288530(3);
    func_00288530(4);
}
