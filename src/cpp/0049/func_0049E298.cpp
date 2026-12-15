#include "common.h"

struct Entry_0049E298 {
    virtual ~Entry_0049E298();
};

struct Node_0049E298 {
    Node_0049E298 *next;
    Node_0049E298 *prev;
    Entry_0049E298 *data;
};

struct It_0049E298 {
    Node_0049E298 *node;
    It_0049E298() {}
    It_0049E298(Node_0049E298 *n) : node(n) {}
    It_0049E298(const It_0049E298 &o) : node(o.node) {}
    bool operator!=(const It_0049E298 &o) const { return node != o.node; }
    It_0049E298 operator++(int) { It_0049E298 t = *this; node = node->next; return t; }
    It_0049E298 operator--(int) { It_0049E298 t = *this; node = node->prev; return t; }
    Entry_0049E298 *&operator*() const { return node->data; }
};

struct List_0049E298 {
    Node_0049E298 *head;
    s32 pad4;
    s32 count;
    It_0049E298 begin() { return It_0049E298(head->next); }
    It_0049E298 end() { return It_0049E298(head); }
};

extern s32 D_0063D580;
extern "C" s32 func_00167A14(Entry_0049E298 *, s32, f32);
extern "C" Node_0049E298 **func_0049E3F0(Node_0049E298 **, List_0049E298 *, Node_0049E298 **);

extern "C" void func_0049E298(List_0049E298 *list, s32 arg, f32 time)
{
    for (It_0049E298 it = list->begin(); it != list->end(); it++) {
        if (func_00167A14(*it, arg, time) == 2) {
            delete *it;
            {
                It_0049E298 next;
                It_0049E298 old = it;
                func_0049E3F0(&next.node, list, &old.node);
                it = next;
            }
            if (--list->count < 0)
                list->count = 0;
            --D_0063D580;
            it--;
        }
    }
}
