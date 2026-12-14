// Destructor of a holder of one heap-allocated container: empties the container, releases its storage and deletes
// it. Retail keeps both destructor copies: the base-object one (D2) at 0x00376698 and the complete-object one (D1) at
// 0x003766DC.
#include "common.h"

extern "C" {
void func_005D9780(void *, void *, s32) throw();
void func_005D99A4(void *) throw();
}

struct Container_00376698 {
    void *first;
    void *last;
    void *begin() { return first; }
    void *end() { return last; }
    ~Container_00376698()
    {
        func_005D9780(begin(), end(), 0);
        func_005D99A4(this);
    }
};

struct Owner_00376698 {
    Container_00376698 *p;
    ~Owner_00376698() { delete p; }
};

struct B_00376698 {
    Owner_00376698 items;
    ~B_00376698();
};

B_00376698::~B_00376698()
{
}
