#include "common.h"

struct Item {
    virtual ~Item();
    u8 fields[0x50 - 4];
};
struct Vector {
    void *allocator;
    Item *start;
    Item *finish;
    Item *capacity;
    ~Vector() {}
};
extern "C" void func_0036EDE8(void *);

extern "C" void func_0051D2B4(Vector *self)
{
    Item *end = self->finish;
    for (Item *p = self->start; p != end; ++p)
        p->~Item();
    if (self->start)
        func_0036EDE8(self->start);
    self->~Vector();
}
