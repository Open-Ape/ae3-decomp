#include "common.h"

struct Entry_0049CD3C {
    u8 pad0[0x38];
    f32 order;
};

struct Node_0049CD3C {
    Node_0049CD3C *next;
    Node_0049CD3C *prev;
    Entry_0049CD3C *data;
};

struct It_0049CD3C {
    Node_0049CD3C *node;
    It_0049CD3C(Node_0049CD3C *n) : node(n) {}
    It_0049CD3C(const It_0049CD3C &o) : node(o.node) {}
    bool operator!=(const It_0049CD3C &o) const { return node != o.node; }
    It_0049CD3C operator++(int) { It_0049CD3C t = *this; node = node->next; return t; }
    Entry_0049CD3C *&operator*() const { return node->data; }
};

struct List_0049CD3C;
extern "C" Node_0049CD3C *func_0049D124(List_0049CD3C *, Entry_0049CD3C *const &);

struct List_0049CD3C {
    Node_0049CD3C *head;
    It_0049CD3C begin() { return It_0049CD3C(head->next); }
    It_0049CD3C end() { return It_0049CD3C(head); }
    It_0049CD3C insert(It_0049CD3C pos, Entry_0049CD3C *const &x)
    {
        Node_0049CD3C *tmp = func_0049D124(this, x);
        tmp->next = pos.node;
        tmp->prev = pos.node->prev;
        pos.node->prev->next = tmp;
        pos.node->prev = tmp;
        return tmp;
    }
};

extern "C" void func_0049CD3C(List_0049CD3C *list, Entry_0049CD3C *e)
{
    f32 key = e->order;
    It_0049CD3C pos = list->end();
    for (It_0049CD3C it = list->begin(); it != list->end(); it++) {
        if (key < (*it)->order) {
            pos = it;
            break;
        }
    }
    list->insert(pos, e);
}
