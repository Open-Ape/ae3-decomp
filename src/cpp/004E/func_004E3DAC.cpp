#include "common.h"

struct Node { Node *next, *prev; void *value; };
struct Iter {
    Node *p;
    /* matching device: keep each iterator temporary in a 16-byte slot. */
    u8 pad[12];
    explicit Iter(Node *q) : p(q) {}
    bool operator!=(const Iter &other) const { return p != other.p; }
    Iter &operator++() { p = p->next; return *this; }
    void *operator*() const { return p->value; }
};
struct List {
    Node *root;
    Iter begin() { return Iter(root->next); }
    Iter end() { return Iter(root); }
};

extern "C" bool func_004E3DAC(List *list, void *value)
{
    for (Iter it = list->begin(); it != list->end(); ++it) {
        if (*it == value)
            return true;
    }
    return false;
}
