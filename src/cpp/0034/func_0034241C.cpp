// Destructor of the 0x410-byte object owned by func_0033EFD0's class: releases its polymorphic item at +0x40C,
// then destroys the members at +0x404 and +0x3D0. Retail keeps both destructor copies: the base-object one (D2)
// at 0x0034241C and the complete-object one (D1) at 0x00342468.
#include "common.h"
void operator delete(void *) throw();
struct Item {
    virtual ~Item() throw();
};
template <class T> struct Owned {
    T *p;
    ~Owned() throw() { delete p; }
};
struct B_00347F3C {
    u8 pad[0x34];
    ~B_00347F3C() throw();
};
struct B_005AFEBC {
    u8 pad[8];
    ~B_005AFEBC() throw();
};
struct B_0034241C {
    u8 pad[0x3D0];
    B_00347F3C f3D0;
    B_005AFEBC f404;
    Owned<Item> item;
    ~B_0034241C() throw();
};

B_0034241C::~B_0034241C() throw()
{
}
