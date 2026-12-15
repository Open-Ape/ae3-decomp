#include "common.h"

extern "C" void func_00253580(void *) throw();
extern "C" void *memcpy(void *, const void *, unsigned int) throw();

struct Elem {
    u8 data[0x80];
    Elem() throw() { func_00253580(this); }
    ~Elem() throw();
} __attribute__((aligned(16)));

struct Obj {
    u8 pad[0x3C];
    Elem *elems;
    s32 count;
    s32 x44;
};

extern "C" bool func_00267C24(Obj *self, const void *src)
{
    Elem **slot = &self->elems;
    memcpy(&self->count, src, 8);
    if (*slot != 0)
        return false;
    *slot = new Elem[self->count];
    return true;
}
