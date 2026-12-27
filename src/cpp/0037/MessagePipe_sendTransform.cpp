/* Replaces the entry named `key` in the owner's table by a new one holding the given block. */
#include "common.h"

struct Name { u128 a, b; };
/* The entry's own vectors can also be read as floats; the block rows are a different class. The two types have to
   stay apart: the compiler then knows that the block copy does not touch the vectors at +0x30 and +0x50. */
union Vec { u128 q; f32 f[4]; };
struct Row { u128 q; };
struct Entry;
struct Block;
extern "C" {
Entry *MessageList_find(void *, const Name &);
void MessageList_remove(void *, const Name &);
void _ZdlPv(void *);
void EntityTransform_construct(Block *) throw();
}

struct Block {
    Row v[7];
    Block() { EntityTransform_construct(this); }
};

struct Entry {
    Name name;
    u128 f20;
    Vec f30;
    Row f40;
    Vec f50;
    f32 f60;
    Block block;
    Entry(Name n) throw() : name(n)
    {
        /* matching device: the zero for f30 and f50 goes through a two-element stack temporary (frame size and
         * offset 0xC0). */
        Vec tmp[2];
        tmp[1].q = 0;
        f20 = 0;
        f50 = f30 = tmp[1];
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

extern "C" void MessagePipe_sendTransform(Owner *self, const Name &key, const Block &first)
{
    Name name = key;
    Block x = first;
    Remove(self, name);
    Entry *e = new Entry(name);
    e->block.v[0] = x.v[0];
    e->block.v[1] = x.v[1];
    /* matching device: f40 is cleared here and not in the constructor, so that its store stays behind the first
     * two rows. */
    e->f40.q = 0;
    e->block.v[2] = x.v[2];
    e->block.v[3] = x.v[3];
    e->block.v[4] = x.v[4];
    e->block.v[5] = x.v[5];
    e->block.v[6] = x.v[6];
    Table *t = self->table;
    Entry **items = t->items;
    items[t->n++] = e;
    ++t->count;
}
