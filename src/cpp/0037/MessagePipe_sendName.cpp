#include "common.h"

struct Name { u128 a, b; };
typedef float v4sf __attribute__((vector_size(16)));
union UQ { u128 q; v4sf v; };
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
    void *f60; /* not an s32: its clear passes the table count load */
    Block block;
    Entry(Name n) throw() : name(n)
    {
        /* The zero for f30 and f50 goes through a stack temporary written as a union member (128-bit vector
           class in the original, most likely); the union store is what the table load waits for. */
        UQ tmp[2];
        tmp[1].q = 0;
        f20 = 0;
        f30 = f50 = tmp[1].q;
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

/* Puts a message into the pipe that carries another name as its value, replacing a waiting one with the same message
 * name. */
extern "C" void MessagePipe_sendName(Owner *self, const Name &key, const Name &first)
{
    Name name = key;
    Name x = first;
    Remove(self, name);
    Entry *e = new Entry(name);
    Table *t = self->table;
    Entry **items = t->items;
    items[t->n++] = e;
    ++t->count;
    e->f20 = x.a;
    e->f30 = x.b;
}
