#include "common.h"

typedef unsigned int size_t;
inline void *operator new(size_t, void *p) throw() { return p; }

namespace std {
void __throw_out_of_range(const char *);
}

extern "C" char D_006DBF60[];
extern "C" void *func_0044E420(u32);

/* A checked array lookup selects a circular list. The payload is inferred to be a handle. */
struct Handle {
    void *value;
    Handle(void *p) : value(p) {}
    Handle(const Handle &other) : value(other.value) {}
};

struct Node {
    Node *next, *prev;
    Handle data;
};

struct Iterator {
    Node *node;
    Iterator() {}
    Iterator(const Iterator &it) : node(it.node) {}
};

struct List {
    Node *end;
};

struct Lists_001EACDC {
    u8 pad[4];
    List **start, **finish, **limit;

    List *&at(u32 index) const
    {
        if (index >= (u32)(finish - start))
            std::__throw_out_of_range(D_006DBF60);
        return start[index];
    }
};

extern "C" void func_001EACDC(Lists_001EACDC *self, void *value, u32 index)
{
    /* matching device: keep the returned iterator slot before the insertion position and payload. */
    Iterator result, pos;
    Handle handle(value);
    pos.node = self->at(index)->end;
    Node *node = (Node *)func_0044E420(sizeof(Node));
    new (&node->data) Handle(handle);
    node->next = pos.node;
    node->prev = pos.node->prev;
    pos.node->prev->next = node;
    pos.node->prev = node;
    result.node = node;
}
