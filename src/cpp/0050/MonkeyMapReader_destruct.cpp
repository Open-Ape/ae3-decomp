// MonkeyMapReader_destruct: destructor of the class whose vtable is at 0x006AF468 (the deleting copy is MonkeyMapReader_delete).
// Destroys and frees its array of 0x30-byte records at 0x50, then the base class.
#include "common.h"

struct Record {
    u8 data[0x30];
};

extern "C" {
extern char MonkeyMapReader_vtable[];
void vector_destroyPointers_MonkeyMapEntry(Record *first, Record *last, s32) throw();
void vector_free_MonkeyMapEntry(Record *first, s32 count) throw();
void XmlReader_destruct_base(void *) throw();
}

struct Base {
    void *table;
    u8 pad004[0x4C];
    ~Base() { XmlReader_destruct_base(this); }
};

struct Object : Base {
    Record *begin;
    Record *end;
    Record *cap;
    ~Object()
    {
        table = MonkeyMapReader_vtable;
        Record *b;
        Record *e;
        b = begin;
        vector_destroyPointers_MonkeyMapEntry(b, e = end, 0);
        vector_free_MonkeyMapEntry(begin, cap - begin);
    }
};

extern "C" void MonkeyMapReader_destruct(Object *self)
{
    self->~Object();
}
