// func_002F2728 and func_002F2910: destructor of the scene class whose vtable is at 0x006B0998 (base-object and
// complete-object copies); its constructor is func_002F25C0. (placeholder class names; see tools/cpp_dtors.py)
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

struct Name {
    u128 a, b;
};

extern "C" {
extern const Name D_00701FF0;
extern const Name D_00702010;
extern void func_002578F0(void *) throw();
extern void func_00267658(void) throw();
extern void *func_00281870(void) throw();
extern void func_002819B0(void *, const Name &) throw();
extern void func_002818B8(void *, const Name &) throw();
}
void operator delete(void *) throw();

struct C_006AF3D8 { virtual ~C_006AF3D8() throw(); u8 pad004[0xBC]; };
struct B_00254FF0 { ~B_00254FF0() throw(); };
struct Child { virtual ~Child() throw(); };

struct C_006B0998 : C_006AF408 {
    u8 pad238[4];
    C_006AF968 f23C;
    C_006AF968 f744;
    u8 padC4C[0x54];
    void *fCA0[2];
    void *fCA8[2];
    Child *fCB0[2];
    void *fCB8[2];
    void *owner;
    u8 padCC4[0x7C];
    s32 fD40;
    B_00254FF0 *fD44;
    u8 padD48[0x28];
    C_006AF3D8 fD70;
    u8 padE30[4];
    void *fE34;
    virtual void key();
    virtual ~C_006B0998();
};

C_006B0998::~C_006B0998()
{
    for (s32 i = 0; i < 2; i++) {
        if (fCA8[i]) {
            func_0025D738(owner, fCA0[i]);
        }
        delete fCB0[i];
    }
    for (s32 i = 0; i < 2; i++) {
        releaseHandle(fCB8[i]);
    }
    releaseHandle(fE34);
    func_0028EA44(&f23C);
    func_0028EA44(&f744);
    func_00288530(2);
    func_00288530(3);
    func_00288530(4);
    func_002578F0(&fD70);
    func_00288530(1);
    if (fD44) {
        func_00267658();
        delete fD44;
        fD44 = 0;
        fD40 = -1;
        func_002819B0(func_00281870(), Name(D_00701FF0));
        func_002818B8(func_00281870(), Name(D_00702010));
    }
}
