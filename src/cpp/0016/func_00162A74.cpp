#include "common.h"

inline void *operator new(unsigned int, void *p) throw() { return p; }
extern "C" void *func_0044E420(u32);

struct Item {
    virtual void slot0();
    virtual void destroy();
};

/* A node carries a pointer after the links. The list has a fixed capacity. */
struct Node { Node *next, *prev; Item *item; };
struct Iter {
    Node *p;
    Iter(Node *n) : p(n) {}
    Iter(const Iter &it) : p(it.p) {}
};
struct List {
    Node *head;
    s32 capacity, count;
    Iter insert(Iter pos, Item *const &item) {
        Node *n = (Node *)func_0044E420(sizeof(Node));
        new (&n->item) Item *(item);
        n->next = pos.p;
        n->prev = pos.p->prev;
        pos.p->prev->next = n;
        pos.p->prev = n;
        return n;
    }
    int add(Item *item) {
        /* matching device: keep the new item in its own stack slot. */
        asm("" : "+m"(item));
        int status = 0x8000;
        if (capacity > count) {
            insert(head->next, item);
            ++count;
            status = 0;
        }
        return status;
    }
};
struct Factory {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual Item *make(s32);
    u8 pad[16];
    List *list;
};
extern "C" s32 func_00162C5C(Factory *, s32);

extern "C" s32 func_00162A74(Factory *self, s32 count)
{
    Item *item;
    s32 made = 0;
    s32 again = 0;
    for (; count > 0; --count) {
        if (self->list->capacity - self->list->count <= 0)
            continue;
        s32 id = func_00162C5C(self, again);
        again = 1;
        if (!id)
            continue;
        item = self->make(id);
        if (!item)
            continue;
        if (self->list->add(item))
            goto fail;
        ++made;
    }
    return made;
fail:
    if (item)
        item->destroy();
    return made;
}
