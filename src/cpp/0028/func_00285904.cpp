// Destructor of a holder of one heap-allocated container: empties the container, releases its storage and deletes
// it. Retail keeps both destructor copies: the base-object one (D2) at 0x00285904 and the complete-object one (D1) at
// 0x00285948.
#include "common.h"

extern "C" {
void func_0051F044(void *, void *, s32) throw();
void func_0051FC90(void *) throw();
}

struct Container_00285904 {
    void *first;
    void *last;
    void *begin() { return first; }
    void *end() { return last; }
    ~Container_00285904()
    {
        func_0051F044(begin(), end(), 0);
        func_0051FC90(this);
    }
};

struct Owner_00285904 {
    Container_00285904 *p;
    ~Owner_00285904() { delete p; }
};

struct B_00285904 {
    Owner_00285904 items;
    ~B_00285904();
};

B_00285904::~B_00285904()
{
}
