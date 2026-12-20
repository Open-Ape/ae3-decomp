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

extern "C" s32 func_0027899C(Node *, Node *);
extern "C" void func_00278AF4(Graph *self)
{
    Iter it(0), jt(0);
    for (it = self->begin(); it != self->end(); ++it) {
        (*it)->count = 0;
        for (jt = self->begin(); jt != self->end(); ++jt) {
            if (it != jt && func_0027899C(*it, *jt)) {
                Node *other = *jt;
                Node *n = *it;
                n->links[n->count++] = other;
            }
        }
    }
}
