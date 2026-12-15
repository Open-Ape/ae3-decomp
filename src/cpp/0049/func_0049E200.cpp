#include "common.h"

struct Entry_0049E200 {
    virtual ~Entry_0049E200();
};

struct Node_0049E200 {
    Node_0049E200 *next;
    Node_0049E200 *prev;
    Entry_0049E200 *data;
};

struct It_0049E200 {
    Node_0049E200 *node;
    It_0049E200(Node_0049E200 *n) : node(n) {}
    It_0049E200(const It_0049E200 &o) : node(o.node) {}
    bool operator!=(const It_0049E200 &o) const { return node != o.node; }
    It_0049E200 operator++(int) { It_0049E200 t = *this; node = node->next; return t; }
    Entry_0049E200 *&operator*() const { return node->data; }
};

struct List_0049E200 {
    Node_0049E200 *head;
    s32 pad4;
    s32 count;
    It_0049E200 begin() { return It_0049E200(head->next); }
    It_0049E200 end() { return It_0049E200(head); }
};

extern s32 D_0063D580;
extern "C" void func_0049E440(List_0049E200 *);
extern "C" void func_0049E3D0(Node_0049E200 *, s32);

extern "C" void func_0049E200(List_0049E200 *list)
{
    for (It_0049E200 it = list->begin(); it != list->end(); it++) {
        delete *it;
    }
    D_0063D580 -= list->count;
    func_0049E440(list);
    func_0049E3D0(list->head, 1);
}
