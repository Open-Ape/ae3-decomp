#include "common.h"
#include "m2c_ee_packed.h"

// Adds or replaces an entry of an object's record list; the key is an id and a 32-byte name.
// Field and type names are guesses.

typedef unsigned int size_t;
void *operator new(size_t);

static inline s32 Equal(s128 a, s128 b)
{
    u64 differs = ~(u64)m2c_ee_ppach(0, m2c_ee_pceqw(a, b));
    s32 result;
    /* matching device: test the inverted comparison for zero without a bool conversion */
    asm("sltiu %0,%1,1" : "=r"(result) : "r"(differs));
    return result;
}

struct Name {
    s128 lo, hi;
    bool operator==(const Name &o) const { return Equal(lo, o.lo) && Equal(hi, o.hi); }
};
struct Record {
    Name name;
    s32 id, unk24, unk28, unk2C;
    bool unk30;
};
// The library's default allocator argument; its copy constructor gives it a stack slot.
struct Allocator {
    Allocator() {}
    Allocator(const Allocator &) {}
};
struct Iter {
    Record *p;
    Iter(Record *q) : p(q) {}
    Record &operator*() const { return *p; }
    Record *operator->() const { return p; }
    Iter &operator++() { ++p; return *this; }
    bool operator!=(const Iter &o) const { return p != o.p; }
};
struct Table;

extern "C" {
void func_005146A4(Record *, const Record *);              // copy constructor
void func_005143DC(Table *, Record *, const Record &);     // insert, growing the storage
}

struct Table {
    Record *start, *finish, *limit;
    explicit Table(const Allocator & = Allocator()) : start(0), finish(0), limit(0) {}
    Iter begin() { return Iter(start); }
    Iter end() { return Iter(finish); }
    void push_back(const Record &r)
    {
        if (finish != limit) {
            if (finish) func_005146A4(finish, &r);
            ++finish;
        } else
            func_005143DC(this, finish, r);
    }
};
struct Owner {
    u8 unk0[0x40];
    Table *records;
};

extern "C" s32 func_00269E08(Owner *self, s32 id, s32 arg2, const Name &name, s32 arg4)
{
    if (!self->records) self->records = new Table;
    Record record;
    /* matching device: this order of assignments gives the retail store order */
    record.unk24 = arg2;
    record.unk30 = false;
    record.name = name;
    record.unk2C = arg4;
    record.id = id;
    record.unk28 = 0;
    for (Iter it = self->records->begin(); it != self->records->end(); ++it) {
        if (it->id == id && it->name == name) {
            *it = record;
            return 1;
        }
    }
    self->records->push_back(record);
    return 1;
}
