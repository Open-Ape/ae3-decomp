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

extern "C" s32 SceneZone_touchesSphere(Entry *, u128);
/* Finds the zone at a place; looks first in the zone of the last time and its neighbors because that is mostly enough. */
extern "C" Entry *SceneZonesImpl_findAt(Manager *m, u128 key, Entry *root)
{
    if (root) {
        if (SceneZone_touchesSphere(root, key))
            return root;
        for (int i = 0; i < root->count; ++i) {
            if (SceneZone_touchesSphere(root->children[i], key))
                return root->children[i];
        }
    }
    for (Iterator<Entry *> it = m->begin(); it != m->end(); ++it) {
        if (SceneZone_touchesSphere(*it, key))
            return *it;
    }
    return 0;
}
