// func_001E2950, func_001E29B4 and func_001E2A18: the three destructor copies of the class whose vtable is at
// 0x006AD530 (base-object, complete-object, deleting). Frees the range object held at 0x14, then the base class.
// (placeholder class names; see tools/cpp_dtors.py)
#include "common.h"

extern "C" {
void func_004C9964(char *, char *, int) throw();
void func_004CA9F8(void *) throw();
}

struct B_001EF33C {
    virtual ~B_001EF33C() throw();
    u8 pad004[0x10];
};

struct Range {
    char *first;
    char *last;
    ~Range() throw()
    {
        char *a = first;
        char *b = last;
        func_004C9964(a, b, 0);
        func_004CA9F8(this);
    }
};

struct C_006AD530 : B_001EF33C {
    Range *member;
    virtual void key();
    virtual ~C_006AD530() throw();
};

C_006AD530::~C_006AD530() throw()
{
    delete member;
}
