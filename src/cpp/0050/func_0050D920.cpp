// func_0050D920: destructor of the class whose vtable is at 0x006AF468 (the deleting copy is func_0050D8B4).
// Destroys and frees its array of 0x30-byte records at 0x50, then the base class.
#include "common.h"

struct Record {
    u8 data[0x30];
};

extern "C" {
extern char D_006AF470[];
void func_0050DC60(Record *first, Record *last, s32) throw();
void func_0050DC2C(Record *first, s32 count) throw();
void func_0036C308(void *) throw();
}

struct Base {
    void *table;
    u8 pad004[0x4C];
    ~Base() { func_0036C308(this); }
};

struct Object : Base {
    Record *begin;
    Record *end;
    Record *cap;
    ~Object()
    {
        table = D_006AF470;
        Record *b;
        Record *e;
        b = begin;
        func_0050DC60(b, e = end, 0);
        func_0050DC2C(begin, cap - begin);
    }
};

extern "C" void func_0050D920(Object *self)
{
    self->~Object();
}
