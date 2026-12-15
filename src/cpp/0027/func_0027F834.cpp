#include "common.h"

extern "C" void func_00441F40(void *);

struct Matrix {
    u128 r[4];
    Matrix() { func_00441F40(this); }
};

struct Entry {
    s32 id;
    bool b4;
    bool b5;
    Matrix m0;
    Matrix m1;
    Entry(s32 v) : id(v), b4(false), b5(false) {}
};

struct Vector {
    Entry *start, *finish, *end;
};

struct Owner {
    u8 pad[0x34];
    Vector *items;
};

extern "C" {
void func_0051CD50(Entry *, const Entry *);
void func_0051B7FC(Vector *, Entry *, const Entry *);

void func_0027F834(Owner *self, s32 v)
{
    Vector *items = self->items;
    Entry e(v);
    if (items->finish != items->end) {
        if (items->finish)
            func_0051CD50(items->finish, &e);
        ++items->finish;
    } else {
        func_0051B7FC(items, items->finish, &e);
    }
}
}
