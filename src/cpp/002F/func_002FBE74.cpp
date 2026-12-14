// func_002FBE74 and func_002FC050: destructor of the scene class whose vtable is at 0x006B0A98 (base-object and
// complete-object copies). Detaches its 2x2 grid from the owner, deletes three owned objects, releases a handle,
// then its members and the base class. (placeholder class names; see tools/cpp_dtors.py)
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

extern "C" {
extern void func_002578F0(void *) throw();
extern void func_003647B8(void) throw();
extern void func_00283D30(s32, s32, s32, s32) throw();
}
void operator delete(void *) throw();

struct C_006AF3D8 { virtual ~C_006AF3D8() throw(); u8 pad004[0xBC]; };
struct B_00275BC4 { ~B_00275BC4() throw(); };

struct C_006B0A98 : C_006AF408 {
    u8 pad238[4];
    C_006AF968 f23C;
    C_006AF968 f744;
    C_006AF968 fC4C[2];
    u8 pad165C[8];
    void *owner;
    u8 pad1668[0x48];
    void *grid[2][2];
    void *gridHandles[2][2];
    u8 pad16D0[0x10];
    B_00275BC4 *items[2];
    u8 pad16E8[8];
    B_00275BC4 *item;
    u8 pad16F4[0x10C];
    C_006AF3D8 f1800;
    u8 pad18C0[4];
    void *handle;
    virtual void key();
    virtual ~C_006B0A98();
};

C_006B0A98::~C_006B0A98()
{
    for (s32 row = 0; row < 2; row++) {
        for (s32 column = 0; column < 2; column++) {
            if (grid[row][column]) {
                func_0025D738(owner, gridHandles[row][column]);
            }
        }
    }
    for (s32 i = 0; i < 2; i++) {
        delete items[i];
    }
    delete item;
    releaseHandle(handle);
    func_002578F0(&f1800);
    func_0028EA44(&f23C);
    func_0028EA44(&f744);
    func_0028EA44(&fC4C[0]);
    func_0028EA44(&fC4C[1]);
    func_00288530(2);
    func_00288530(3);
    func_00288530(4);
    func_00288530(1);
    func_003647B8();
    func_00283D30(0, 0, 0, 128);
    func_0025D618(owner);
}
