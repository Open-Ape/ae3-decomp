// Destructor of an object that owns a list at 0x10: detaches itself, releases its resource when one is loaded, and
// then destroys the list. Retail keeps both destructor copies: the base-object one (D2) at 0x00388384 and the
// complete-object one (D1) at 0x003883D4.
#include "common.h"

struct B_00388384;
struct List_00388384;
extern "C" {
void func_00387F10(B_00388384 *) throw();
s32 func_0037052C(s32) throw();
s32 func_003704E8(s32) throw();
void func_001F0268(s32) throw();
void func_002A8B74(List_00388384 *) throw();
}

struct List_00388384 {
    void *head;
    void *pool;
    ~List_00388384() { func_002A8B74(this); }
};

struct B_00388384 {
    u8 pad0[0x10];
    List_00388384 list;
    s32 resource;
    ~B_00388384();
};

B_00388384::~B_00388384()
{
    func_00387F10(this);
    if (func_0037052C(resource) & 0xFF) {
        func_001F0268(func_003704E8(resource));
    }
}
