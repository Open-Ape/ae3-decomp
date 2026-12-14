// Constructor of the shop item table (the class destroyed by func_002293B4): clears its two vectors and opens
// "/etc/shop/itemdata.bin" through the archive manager. Retail keeps both constructor copies: the base-object one
// (C2) at 0x002292BC and the complete-object one (C1) at 0x00229338.
// Needed for the match: the vector members are zeroed directly while each allocator temporary keeps a stack
// slot (frame 0x30).
#include "common.h"
extern "C" {
void *func_00252E1C(void);
s32 func_00252C18(void *);
s32 func_00252C70(void *, const char *, s32, s32, s32, s32);
}
struct Alloc {
    Alloc() throw() {}
    Alloc(const Alloc &) throw() {}
    ~Alloc() throw() {}
};
static inline s32 *EmptyStorage(const Alloc &a = Alloc()) throw() { return 0; }
struct Vec {
    s32 *start, *finish, *cap;
};
struct B_002293B4 {
    s32 id;
    s32 loaded;
    Vec a, b;
    B_002293B4();
};

B_002293B4::B_002293B4()
{
    a.start = EmptyStorage();
    a.finish = 0;
    a.cap = 0;
    b.start = EmptyStorage();
    b.finish = 0;
    b.cap = 0;
    void *m = func_00252E1C();
    id = func_00252C70(m, "/etc/shop/itemdata.bin", func_00252C18(m), 0x40, -1, -1);
    loaded = 1;
}
