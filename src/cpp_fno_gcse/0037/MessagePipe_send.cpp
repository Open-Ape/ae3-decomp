/* matching device: -fno-gcse keeps the zero argument in a register through the first scheduling pass, as the
 * value parameter is in MessagePipe_sendNumber. */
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
    Entry(Name n, f32 value) throw() : name(n)
    {
        /* matching device: the zero for f30 and f50 goes through a two-element stack temporary (frame size and
         * offset 0x90); it is written through a union member, so the later table loads order behind it. */
        Quad tmp[2];
        tmp[1].q = 0;
        f20 = 0;
        /* matching device: read the zero back before f60 is set and store it afterwards; this fixes the store order. */
        u128 zero = tmp[1].q;
        f40 = 0;
        f60 = value;
        f50 = f30 = zero;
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

/* Replaces the entry stored under this name with a fresh one that carries the given value. */
static inline void Replace(Owner *self, const Name &key, f32 value)
{
    Name name = key;
    Remove(self, name);
    Entry *e = new Entry(name, value);
    Table *t = self->table;
    Entry **items = t->items;
    items[t->n++] = e;
    ++t->count;
}

/* The form of MessagePipe_sendNumber without a value. */
extern "C" void MessagePipe_send(Owner *self, const Name &key)
{
    Replace(self, key, 0.0f);
}
