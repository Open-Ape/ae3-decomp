// EntityOwnedEffectList_draw: updates every item of the owner's list; an item whose done flag is set is collected in the vector
// instead. The collected items are then released and erased from the list, and the vector is emptied.
// vector_insert_EffectIterator = vector::_M_insert_aux, list_freeNode_EntityOwnedEffect = node deallocation, vector_copy_EffectIterator = copy,
// vector_destroyRange_EffectIterator = _Destroy(first, last) of the list iterators.
#include "common.h"

struct Item {
    virtual void slot0();
    virtual void finish();
    virtual void slot2();
    virtual void slot3();
    /* Tentative name for slot 4, called on non-null items before they leave the list. */
    virtual void release();
    bool done;
};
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
    Iter(NodeBase *n) : IterBase(n) {}
    Iter(const Iter &x) : IterBase(x.node) {}
    Item *&operator*() const { return ((Node *)node)->value; }
    Iter &operator++() { incr(); return *this; }
};

extern "C" void list_freeNode_EntityOwnedEffect(Node *p, s32 n) throw();

struct List {
    Node *head;
    Iter begin() { return Iter(head->next); }
    Iter end() { return Iter(head); }
    Iter erase(Iter pos)
    {
        NodeBase *next = pos.node->next;
        NodeBase *prev = pos.node->prev;
        Node *n = (Node *)pos.node;
        prev->next = next;
        next->prev = prev;
        list_freeNode_EntityOwnedEffect(n, 1);
        return Iter(next);
    }
};

/* The vector's iterator. */
struct VIter {
    Iter *cur;
    VIter() : cur(0) {}
    explicit VIter(Iter *const &p) : cur(p) {}
    Iter &operator*() const { return *cur; }
    VIter &operator++() { ++cur; return *this; }
    Iter *const &base() const { return cur; }
};
inline bool operator!=(const VIter &a, const VIter &b) { return a.base() != b.base(); }
inline s32 operator-(const VIter &a, const VIter &b) { return a.base() - b.base(); }

struct Vec;
extern "C" {
void vector_insert_EffectIterator(Vec *v, Iter *pos, const Iter &x) throw();
Iter *vector_copy_EffectIterator(Iter *first, Iter *last, Iter *out, s32) throw();
void vector_destroyRange_EffectIterator(Iter *first, Iter *last, s32) throw();
}
inline void *operator new(unsigned int, void *p) throw() { return p; }

/* matching device: expand the empty tail copy of the first clear in place. */
inline __attribute__((always_inline)) Iter *copy(Iter *first, Iter *last, Iter *out)
{
    for (s32 n = last - first; n > 0; --n) { out->node = first->node; ++first; ++out; }
    return out;
}
inline void destroy(Iter *) {}
inline void destroy_aux(VIter first, VIter last)
{
    for (; first != last; ++first) destroy(&*first);
}
inline void destroy(VIter first, VIter last) { destroy_aux(first, last); }

struct Vec {
    Iter *start, *finish, *limit;
    VIter begin() { return VIter(start); }
    VIter end() { return VIter(finish); }
    void clear()
    {
        VIter first = begin();
        VIter last = end();
        destroy(VIter(copy(last.base(), end().base(), first.base())), end());
        finish = finish - (last - first);
    }
};

struct Table {
    List items;
    Vec dead;
};
struct Owner {
    Table *table;
};

extern "C" void EntityOwnedEffectList_draw(Owner *self)
{
    self->table->dead.clear();
    Iter it = self->table->items.begin();
    for (; it != self->table->items.end(); ++it) {
        Item *item = *it;
        if (!item->done) {
            item->finish();
        } else {
            /* vector::push_back. matching device: test the vector through its owner, pass it by its own address. */
            Table *t = self->table;
            Vec *dead = &t->dead;
            if (t->dead.finish != t->dead.limit) {
                new (t->dead.finish) Iter(it);
                ++t->dead.finish;
            } else {
                vector_insert_EffectIterator(dead, t->dead.finish, it);
            }
        }
    }
    VIter dead;
    for (dead = self->table->dead.begin(); dead != self->table->dead.end(); ++dead) {
        Iter pos = *dead;
        if (*pos) (*pos)->release();
        self->table->items.erase(pos);
    }
    /* vector::clear with the copy and the destruction left out of line */
    Table *t = self->table;
    Iter *first = t->dead.start;
    Iter *last = t->dead.finish;
    Iter *end = vector_copy_EffectIterator(last, last, first, 0);
    s32 count = last - first;
    vector_destroyRange_EffectIterator(end, t->dead.finish, 0);
    t->dead.finish = t->dead.finish - count;
}
