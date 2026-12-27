#include "common.h"

template <typename T>
class ArrayIterator {
    T *cur;
public:
    explicit ArrayIterator(T *p) : cur(p) {}
    T &operator*() const { return *cur; }
    ArrayIterator &operator++() { ++cur; return *this; }
    T *base() const { return cur; }
};

template <typename T>
inline bool operator!=(const ArrayIterator<T> &a, const ArrayIterator<T> &b) { return a.base() != b.base(); }

/* Each entry keeps a count and a trailing array of related entries. */
struct Node {
    u8 pad0[0x7C];
    s32 count;
    Node *links[0];
};

typedef ArrayIterator<Node *> Iter;
struct Graph {
    u8 pad0[0xC];
    Node **first, **last;
    Iter begin() { return Iter(first); }
    Iter end() { return Iter(last); }
};

extern "C" s32 SceneZone_touches(Node *, Node *);
/* Finds for every zone the zones that overlap it, so that they can be used as soon as a point is in the zone. */
extern "C" void SceneZonesImpl_linkNeighbors(Graph *self)
{
    Iter it(0), jt(0);
    for (it = self->begin(); it != self->end(); ++it) {
        (*it)->count = 0;
        for (jt = self->begin(); jt != self->end(); ++jt) {
            if (it != jt && SceneZone_touches(*it, *jt)) {
                Node *other = *jt;
                Node *n = *it;
                n->links[n->count++] = other;
            }
        }
    }
}
