#include "common.h"

extern "C" void *func_0044E420(unsigned int n);

namespace {

/* Inferred list node layout. Each insertion copies two aligned quadwords. */
struct Payload {
    u128 a, b;
};

struct Node {
    Node *next;
    Node *prev;
    Payload data;
};

struct Iter {
    Node *node;

    Iter(Node *n) : node(n) {}
    Iter(const Iter &o) : node(o.node) {}
};

struct List {
    Node *node;

    Node *create_node(const Payload &x) {
        Node *p = (Node *)func_0044E420(sizeof(Node));
        Payload *dst = &p->data;
        /* matching device: keep the placement check separate from the two stores. */
        asm("" : "+r"(dst) : : "memory");
        if (dst) {
            p->data = x;
        }
        return p;
    }

    Iter end() { return Iter(node); }

    Iter insert(Iter pos, const Payload &x) {
        Node *tmp = create_node(x);
        tmp->next = pos.node;
        tmp->prev = pos.node->prev;
        pos.node->prev->next = tmp;
        pos.node->prev = tmp;
        return tmp;
    }

    void push_back(const Payload &x) { insert(end(), x); }
};

struct Obj {
    u8 pad[0x10];
    Payload payload;
};

} // namespace

extern "C" List *D_00630280;

extern "C" void func_0010DA84(Obj *self)
{
    D_00630280->push_back(self->payload);
}
