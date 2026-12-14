// func_003065CC and func_0030676C: destructor of the scene class whose vtable is at 0x006B0AC8 (base-object and
// complete-object copies). Releases a 2x2 table of handles, then its members and the base class.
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
struct B_0028EA44 { virtual ~B_0028EA44(); };
struct C_006AF968 : B_0028EA44 { virtual ~C_006AF968() throw(); u8 pad004[0x504]; };

static inline void releaseHandle(void *const &h)
{
    if ((u8)func_0037052C(h)) {
        func_001F0268(func_003704E8(h));
    }
}

struct Entry { virtual ~Entry() throw(); u8 pad004[0x18]; };

struct C_006B0AC8 : C_006AF408 {
    u8 pad238[4];
    C_006AF968 f23C;
    C_006AF968 f744[2];
    C_006AF968 f1154[2];
    u8 pad1B64[0x2C];
    Entry entries[2];
    u8 pad1BC8[0x40];
    void *handles[2][2];
    virtual void key();
    virtual ~C_006B0AC8();
};

C_006B0AC8::~C_006B0AC8()
{
    for (s32 j = 0; j < 2; j++) {
        for (s32 i = 0; i < 2; i++) {
            releaseHandle(handles[i][j]);
        }
    }
    func_0028EA44(&f23C);
    for (s32 i = 0; i < 2; i++) {
        func_0028EA44(&f744[i]);
        func_0028EA44(&f1154[i]);
    }
    func_00288530(3);
    func_00288530(5);
    func_00288530(4);
}
