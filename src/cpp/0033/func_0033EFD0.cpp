// Destructor (vtable D_006B37E0): releases its two owned objects, the polymorphic one at +0x44 first.
// Retail keeps both destructor copies: the base-object one (D2) at 0x0033EFD0 and the complete-object one (D1)
// at 0x0033F034.
// Needed for the match: the pointers are owning members whose inline destructors do the delete (a delete in the
// destructor body would end in a tail jump).
#include "common.h"
void operator delete(void *) throw();
struct Item {
    virtual ~Item() throw();
};
struct B_0034241C {
    ~B_0034241C() throw();
};
template <class T> struct Owned {
    T *p;
    ~Owned() throw() { delete p; }
};
struct C_006B37D8 {
    u8 pad04[0x3C];
    Owned<B_0034241C> list;
    Owned<Item> item;
    virtual void key();
    ~C_006B37D8();
};

C_006B37D8::~C_006B37D8()
{
}
