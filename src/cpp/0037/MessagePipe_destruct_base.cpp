// Destructor (vtable MessagePipe_vtable): deletes the owned holder, whose own destructor frees every item of its array
// and clears the count. Retail keeps both destructor copies: the base-object one (D2) at 0x0037D62C and the
// complete-object one (D1) at 0x0037D6B8.
// Needed for the match: the item array through a pointer local declared inside the loop body (keeps the index
// shift in the loop).
#include "common.h"
void operator delete(void *) throw();
struct Array {
    s32 count;
    void *item[1];
    void Clear()
    {
        for (s32 i = 0; i < count; i++) {
            void **p = item;
            operator delete(p[i]);
        }
        count = 0;
    }
};
struct Holder {
    s32 f0;
    Array items;
    ~Holder() { items.Clear(); }
};
struct MessagePipe {
    Holder *holder;
    virtual void key();
    virtual ~MessagePipe();
};

MessagePipe::~MessagePipe()
{
    delete holder;
}
