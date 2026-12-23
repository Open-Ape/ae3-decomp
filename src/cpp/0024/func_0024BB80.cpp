// Destructor of DemoStream (demo_stream.h): removes the stream from the list of all streams, D_0072D440 (created on
// first use), then destroys its link, the first member. Retail keeps both destructor copies: the base-object one (D2)
// at 0x0024BB80 and the complete-object one (D1) at 0x0024BBE4.
#include "common.h"

struct B_0024BB80;
struct Link_0024BB80;
struct List_0024BB80 {
    void *vtable;
    s32 size;
};

extern "C" {
extern char D_006AF338[];
extern s8 D_0072D398;
extern List_0024BB80 D_0072D440;
void func_005085C8(List_0024BB80 *, B_0024BB80 *) throw();
void func_00508504(Link_0024BB80 *) throw();
}

struct Link_0024BB80 {
    s32 value;
    ~Link_0024BB80() { func_00508504(this); }
};

struct B_0024BB80 {
    Link_0024BB80 link;
    ~B_0024BB80();
};

B_0024BB80::~B_0024BB80()
{
    if (!D_0072D398) {
        D_0072D440.vtable = D_006AF338;
        D_0072D440.size = 0;
        D_0072D398 = 1;
    }
    func_005085C8(&D_0072D440, this);
}
