// func_00309964 and func_00309A84: destructor of the scene class whose vtable is at 0x006B0AF8 (base-object and
// complete-object copies). Detaches its 2x2 grid from the owner, releases a 2x2 table of handles, then the member at
// 0x238 and the base class. (placeholder class names; see tools/cpp_dtors.py)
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

struct C_006B0AF8 : C_006AF408 {
    C_006AF968 f238;
    void *grid[2][2];
    void *gridHandles[2][2];
    u8 pad760[0x44];
    void *handles[2][2];
    void *owner;
    virtual void key();
    virtual ~C_006B0AF8();
};

C_006B0AF8::~C_006B0AF8()
{
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            if (grid[row][column]) {
                func_0025D738(owner, gridHandles[row][column]);
            }
        }
    }
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            releaseHandle(handles[row][column]);
        }
    }
    func_0025D618(owner);
    func_0028EA44(&f238);
    func_00288530(3);
}
