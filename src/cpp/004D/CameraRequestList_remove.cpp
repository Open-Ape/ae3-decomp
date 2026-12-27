#include "common.h"

struct Obj {
    virtual void v0();
    virtual void v1();
};

struct Node {
    Node *next;
    Node *prev;
    Obj *data;
};

struct Iter {
    Node *n;
    Iter() {}
    Iter(Node *p) : n(p) {}
    Iter(const Iter &o) : n(o.n) {}
    bool operator!=(const Iter &o) const { return n != o.n; }
    Obj *&operator*() const { return n->data; }
    Iter operator++(int) { Iter tmp(*this); n = n->next; return tmp; }
};

struct List {
    Node *head;
    Iter begin() { return Iter(head->next); }
    Iter end() { return Iter(head); }
};

extern "C" Iter CameraRequestList_erase(List *list, Iter pos);

/* Takes a request out of the list of a camera; before that the request restores the normal settings. */
extern "C" void CameraRequestList_remove(List *list, Obj *obj) {
    Iter it = list->begin();
    for (; it != list->end(); it++) {
        if (*it == obj) {
            (*it)->v1();
            CameraRequestList_erase(list, it);
            return;
        }
    }
}
