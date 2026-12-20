#include "common.h"

/* Inferred list layout, with a pointer following the two links. */
struct NodeBase {
    NodeBase *next;
    NodeBase *prev;
};

template <class T>
struct ListNode : NodeBase {
    T data;
};

struct IteratorBase {
    NodeBase *node;
    IteratorBase(NodeBase *other) : node(other) {}
    void advance() { node = node->next; }
    bool operator!=(const IteratorBase &other) const { return node != other.node; }
};

template <class T>
struct ListIterator : IteratorBase {
    typedef ListIterator<T> iterator;
    typedef ListIterator<T> Self;
    typedef ListNode<T> NodeType;
    ListIterator(NodeType *other) : IteratorBase(other) {}
    ListIterator(const iterator &other) : IteratorBase(other.node) {}
    T &operator*() const { return ((NodeType *)node)->data; }
    Self operator++(int) { Self tmp = *this; this->advance(); return tmp; }
};

template <class T>
struct List {
    typedef ListNode<T> NodeType;
    typedef ListIterator<T> iterator;
    NodeType *node;
    iterator begin() { return (NodeType *)(node->next); }
    iterator end() { return node; }
};

struct ListEntry {
    u8 pad[0x20];
    s32 field20;
    u8 pad24[8];
    void *first, *second;
};
struct ListOwner { List<ListEntry *> *list; s32 active; };
struct Context { u8 pad[0x28]; void *value; };

extern "C" {
extern bool D_006354E0, D_006354E1, D_006354E4, D_006354E5;
extern Context *D_00649434;
s32 func_00284178();
void func_002805B8(ListEntry *);
void func_0026C9D4(void *);
void func_0027996C(void *);
void func_00281470(ListEntry *, void *);
void func_00280B7C(ListEntry *);
}

static inline bool enabled(bool requested)
{
    return (requested || D_006354E1) && !D_006354E0;
}

extern "C" void func_002819FC(ListOwner *self)
{
    if (func_00284178())
        return;
    self->active = 1;
    for (ListIterator<ListEntry *> it = self->list->begin(); it != self->list->end(); it++) {
        ListEntry *entry = *it;
        if (!entry)
            continue;
        if (!entry->field20) {
            func_002805B8(entry);
            if (enabled(D_006354E4))
                func_0026C9D4(entry->first);
            if (enabled(D_006354E5))
                func_0027996C(entry->second);
            func_00281470(entry, D_00649434->value);
        }
        func_00280B7C(entry);
    }
}
