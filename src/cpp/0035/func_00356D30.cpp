#include "common.h"

extern "C" void func_00352990(void *, s32);
extern char D_006B3D28[];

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
    Base(int n) { func_00352990(this, n); }
};
struct B_00356D30 : Base {
    Array data;
    B_00356D30(int);
};

B_00356D30::B_00356D30(int n) : Base(n), data((table = D_006B3D28, n)) {}
