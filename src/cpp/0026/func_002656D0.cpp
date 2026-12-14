// func_002656D0: appends the value to the name list of entry `index` of the first list in the manager D_006496D8, when the manager
// exists and the index is in range. The entry pointer goes through a temporary with an empty destructor, which
// keeps the call a jal as in retail (a plain call becomes a tail jump).
#include "common.h"

struct String;
struct Item;
struct vector;

struct Entry {
    u8 pad[0x70];
    u8 names[0x10];
    u8 items[0x10];
};

template <class T>
struct PtrList {
    T **first;
    T **last;
    T **end_of_storage;
    s32 size() const { return last - first; }
    T *&operator[](s32 i) { return first[i]; }
};

struct Mgr {
    u8 pad[0x68];
    PtrList<Entry> a;
    PtrList<Entry> b;
};

struct EntryRef {
    Entry *p;
    EntryRef(Entry *e) : p(e) {}
    ~EntryRef() {}
    Entry *operator->() const { return p; }
};

extern Mgr *D_006496D8;
extern "C" void func_00512610(vector *v, const String &x) throw();

extern "C" void func_002656D0(s32 index, const String &value)
{
    Mgr *m = D_006496D8;
    if (m != 0) {
        if (index < m->a.size()) {
            func_00512610((vector *)EntryRef(m->a[index])->names, value);
        }
    }
}
