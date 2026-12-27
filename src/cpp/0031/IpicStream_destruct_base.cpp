// Destructor of an object registered in the shared list D_0072D530 (created on first use): removes itself from the
// list, then destroys its link. Retail keeps both destructor copies: the base-object one (D2) at 0x00318904 and the
// complete-object one (D1) at 0x00318968.
#include "common.h"

struct IpicStream;
struct Link_00318904;
struct List_00318904 {
    void *vtable;
    s32 size;
};

extern "C" {
extern char IpicStreamRing_vtable[];
extern s8 D_0072D3A8;
extern List_00318904 D_0072D530;
void IpicStreamRing_remove(List_00318904 *, IpicStream *) throw();
void IpicStreamLink_destruct(Link_00318904 *) throw();
}

struct Link_00318904 {
    s32 value;
    ~Link_00318904() { IpicStreamLink_destruct(this); }
};

struct IpicStream {
    Link_00318904 link;
    ~IpicStream();
};

IpicStream::~IpicStream()
{
    if (!D_0072D3A8) {
        D_0072D530.vtable = IpicStreamRing_vtable;
        D_0072D530.size = 0;
        D_0072D3A8 = 1;
    }
    IpicStreamRing_remove(&D_0072D530, this);
}
