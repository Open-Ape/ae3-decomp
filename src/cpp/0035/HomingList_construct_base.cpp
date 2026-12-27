#include "common.h"

extern "C" void AimList_construct_base(void *, s32);
extern char HomingList_vtable[];

struct Entry {
    void *ptr;
    int value;
    Entry() : ptr(0) {}
    ~Entry() {}
};
struct Array {
    Entry *entries;
    Array(int n) : entries(new Entry[n]) {}
};
struct Base {
    void *table;
    char padding[0x14];
    Base(int n) { AimList_construct_base(this, n); }
};
struct HomingList : Base {
    Array data;
    HomingList(int);
};

HomingList::HomingList(int n) : Base(n), data((table = HomingList_vtable, n)) {}
