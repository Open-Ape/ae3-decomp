// func_003057F4 and func_003058B0: destructor of the scene class whose vtable is at 0x006B0AA8 (base-object and
// complete-object copies). Releases its five pairs of handles, then the member at 0x238 and the base class.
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

struct C_006B0AA8 : C_006AF408 {
    C_006AF968 f238;
    u8 pad740[0x20];
    void *handles[5][2];
    virtual void key();
    virtual ~C_006B0AA8();
};

C_006B0AA8::~C_006B0AA8()
{
    for (s32 i = 0; i < 5; i++) {
        releaseHandle(handles[i][0]);
        releaseHandle(handles[i][1]);
    }
    func_0028EA44(&f238);
    func_00288530(3);
}
