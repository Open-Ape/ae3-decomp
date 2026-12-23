#include "common.h"

struct Item;
struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};
struct Node : NodeBase {
    Item *value;
};

struct IterBase {
    NodeBase *node;
    IterBase(NodeBase *n) : node(n) {}
    void incr() { node = node->next; }
    bool operator!=(const IterBase &x) const { return node != x.node; }
};

struct Iter : IterBase {
    Iter(Node *n) : IterBase(n) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->value; }
    Iter operator++(int) { Iter tmp = *this; incr(); return tmp; }
    Iter &operator++() { incr(); return *this; }
};

struct List {
    Node *head;
    Iter begin() { return Iter((Node *)head->next); }
    Iter end() { return Iter(head); }
};

struct Item {
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void update(void *, f32);
};

struct Self_00163FBC {
    u8 pad0[0x50];
    u8 unk50[0xC4 - 0x50];
    f32 unkC4;
    u8 padC8[0x120 - 0xC8];
    List *items;
    u8 pad124[0x13C - 0x124];
    bool unk13C;
};

extern "C" f32 func_0016436C(Self_00163FBC *, f32);
extern "C" void func_00163E44(Self_00163FBC *, f32);
extern "C" bool func_00164664(Self_00163FBC *, void *);

extern "C" void func_00163FBC(Self_00163FBC *self)
{
    f32 dt = func_0016436C(self, self->unkC4);
    func_00163E44(self, dt);
    self->unk13C = func_00164664(self, self->unk50);
    if (!self->unk13C) {
        List *l = self->items;
        for (Iter it = l->begin(); it != l->end(); it++) {
            (*it)->update(self->unk50, dt);
        }
    }
}
