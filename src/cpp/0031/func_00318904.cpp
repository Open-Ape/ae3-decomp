// Destructor of an object registered in the shared list D_0072D530 (created on first use): removes itself from the
// list, then destroys its link. Retail keeps both destructor copies: the base-object one (D2) at 0x00318904 and the
// complete-object one (D1) at 0x00318968.
#include "common.h"

struct B_00318904;
struct Link_00318904;
struct List_00318904 {
    void *vtable;
    s32 size;
};

extern "C" {
extern char D_006B1900[];
extern s8 D_0072D3A8;
extern List_00318904 D_0072D530;
void func_0057F128(List_00318904 *, B_00318904 *) throw();
void func_0057F064(Link_00318904 *) throw();
}

struct Link_00318904 {
    s32 value;
    ~Link_00318904() { func_0057F064(this); }
};

struct B_00318904 {
    Link_00318904 link;
    ~B_00318904();
};

B_00318904::~B_00318904()
{
    if (!D_0072D3A8) {
        D_0072D530.vtable = D_006B1900;
        D_0072D530.size = 0;
        D_0072D3A8 = 1;
    }
    func_0057F128(&D_0072D530, this);
}
