#include "common.h"

struct Node {
    Node *next, *prev;
    s32 value;
    f32 time;
};
struct Iter {
    Node *p;
    explicit Iter(Node *n) : p(n) {}
    bool operator!=(const Iter &rhs) const { return p != rhs.p; }
    Iter &operator++() { p = p->next; return *this; }
    Node *operator->() const { return p; }
};
struct List {
    Node *root;
    Iter begin() { return Iter(root->next); }
    Iter end() { return Iter(root); }
};
extern "C" s32 func_002601BC(List *list, s32 *value, f32 time)
{
    Node *root = list->root;
    if (root->next == root)
        return 0;
    if (time <= root->next->time) {
        *value = root->next->value;
        return 1;
    }
    if (root->prev->time <= time) {
        *value = root->prev->value;
        return 1;
    }
    Iter it = list->begin();
    *value = it->value;
    for (++it; it != list->end(); ++it) {
        if (time < it->time)
            return 1;
        *value = it->value;
    }
    return 0;
}
