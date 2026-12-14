// Destructor of a holder of one heap-allocated container: empties the container, releases its storage and deletes
// it. Retail keeps both destructor copies: the base-object one (D2) at 0x0015DBE0 and the complete-object one (D1) at
// 0x0015DC24.
#include "common.h"

extern "C" {
void func_0049B9E4(void *, void *, s32) throw();
void func_0049C4FC(void *) throw();
}

struct Container_0015DBE0 {
    void *first;
    void *last;
    void *begin() { return first; }
    void *end() { return last; }
    ~Container_0015DBE0()
    {
        func_0049B9E4(begin(), end(), 0);
        func_0049C4FC(this);
    }
};

struct Owner_0015DBE0 {
    Container_0015DBE0 *p;
    ~Owner_0015DBE0() { delete p; }
};

struct B_0015DBE0 {
    Owner_0015DBE0 items;
    ~B_0015DBE0();
};

B_0015DBE0::~B_0015DBE0()
{
}
