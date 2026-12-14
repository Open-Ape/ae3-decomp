// Destructor of an object registered in the shared list D_0072D488 (created on first use): removes itself from the list,
// then destroys its link. Retail keeps both destructor copies: the base-object one (D2) at 0x00274E20 and the
// complete-object one (D1) at 0x00274E84.
#include "common.h"

struct B_00274E20;
struct Link_00274E20;
struct List_00274E20 {
    void *vtable;
    s32 size;
};

extern "C" {
extern char D_006AF670[];
extern s8 D_0072C6A8;
extern List_00274E20 D_0072D488;
void func_00519564(List_00274E20 *, B_00274E20 *) throw();
void func_005194A0(Link_00274E20 *) throw();
}

struct Link_00274E20 {
    s32 value;
    ~Link_00274E20() { func_005194A0(this); }
};

struct B_00274E20 {
    Link_00274E20 link;
    ~B_00274E20();
};

B_00274E20::~B_00274E20()
{
    if (!D_0072C6A8) {
        D_0072D488.vtable = D_006AF670;
        D_0072D488.size = 0;
        D_0072C6A8 = 1;
    }
    func_00519564(&D_0072D488, this);
}
