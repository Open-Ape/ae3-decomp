// Destructor of DemoStream (demo_stream.h): removes the stream from the list of all streams, D_0072D440 (created on
// first use), then destroys its link, the first member. Retail keeps both destructor copies: the base-object one (D2)
// at 0x0024BB80 and the complete-object one (D1) at 0x0024BBE4.
#include "common.h"

struct DemoStreamLayout;
struct Link_0024BB80;
struct List_0024BB80 {
    void *vtable;
    s32 size;
};

extern "C" {
extern char DemoStreamRing_vtable[];
extern s8 D_0072D398;
extern List_0024BB80 D_0072D440;
void DemoStreamRing_remove(List_0024BB80 *, DemoStreamLayout *) throw();
void DemoStreamLink_destruct(Link_0024BB80 *) throw();
}

struct Link_0024BB80 {
    s32 value;
    ~Link_0024BB80() { DemoStreamLink_destruct(this); }
};

struct DemoStreamLayout {
    Link_0024BB80 link;
    ~DemoStreamLayout();
};

DemoStreamLayout::~DemoStreamLayout()
{
    if (!D_0072D398) {
        D_0072D440.vtable = DemoStreamRing_vtable;
        D_0072D440.size = 0;
        D_0072D398 = 1;
    }
    DemoStreamRing_remove(&D_0072D440, this);
}
