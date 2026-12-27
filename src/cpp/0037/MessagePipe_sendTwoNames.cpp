/* Replaces the entry named `key` in the owner's table by a new one holding the two given names. */
#include "common.h"

union Quad { u128 q; f32 f[4]; };
struct Name { u128 a, b; };
struct Entry;
struct Block;
extern "C" {
Entry *MessageList_find(void *, const Name &);
void MessageList_remove(void *, const Name &);
void _ZdlPv(void *);
void EntityTransform_construct(Block *) throw();
}

struct Block {
    u128 v[7];
    Block() { EntityTransform_construct(this); }
};

struct Entry {
    Name name;
    u128 f20;
    u128 f30;
    u128 f40;
    u128 f50;
    f32 f60;
    Block block;
    Entry(Name n) throw() : name(n)
    {
        /* matching device: the zero for f30 and f50 goes through a two-element stack temporary (frame size and
         * offset 0x90); it is written through a union member, so the later table loads order behind it. */
        Quad tmp[2];
        tmp[1].q = 0;
        f20 = 0;
        f50 = f30 = tmp[1].q;
        f40 = 0;
        f60 = 0;
    }
};

struct Table {
    s32 count;
    s32 n;
    Entry *items[];
};

struct Owner {
    void *unk0;
    Table *table;
};

static inline void Remove(Owner *self, Name name)
{
    Table *t = self->table;
    Entry *e = MessageList_find(&t->n, name);
    if (e) {
        MessageList_remove(&t->n, name);
        _ZdlPv(e);
        --t->count;
    }
}

extern "C" void MessagePipe_sendTwoNames(Owner *self, const Name &key, const Name &first, const Name &second)
{
    Name name = key;
    Name x = first;
    Name y = second;
    Remove(self, name);
    Entry *e = new Entry(name);
    Table *t = self->table;
    Entry **items = t->items;
    items[t->n++] = e;
    ++t->count;
    e->f20 = x.a;
    e->f30 = x.b;
    e->f40 = y.a;
    e->f50 = y.b;
}
