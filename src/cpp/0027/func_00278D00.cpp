#include "common.h"

template <typename T>
class Iterator {
    T *cur;
public:
    explicit Iterator(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    Iterator &operator++() { ++cur; return *this; }
    T *base() const { return cur; }
};

template <typename T>
inline bool operator!=(const Iterator<T> &a, const Iterator<T> &b) { return a.base() != b.base(); }

/* Count at 0x7c followed by the child pointers, then a separate search of the manager list. */
struct Entry {
    u8 pad[0x7C];
    s32 count;
    Entry *children[0];
};

struct Manager {
    u8 pad[0xC];
    Entry **start, **finish;
    Iterator<Entry *> begin() { return Iterator<Entry *>(start); }
    Iterator<Entry *> end() { return Iterator<Entry *>(finish); }
};

extern "C" s32 func_002789CC(Entry *, u128);
extern "C" Entry *func_00278D00(Manager *m, u128 key, Entry *root)
{
    if (root) {
        if (func_002789CC(root, key))
            return root;
        for (int i = 0; i < root->count; ++i) {
            if (func_002789CC(root->children[i], key))
                return root->children[i];
        }
    }
    for (Iterator<Entry *> it = m->begin(); it != m->end(); ++it) {
        if (func_002789CC(*it, key))
            return *it;
    }
    return 0;
}
