#include "common.h"

struct Name { u128 a, b; };
struct Entry;
struct Table { int count; int root; };
struct Owner { void *table; Table *items; };
extern "C" {
Entry *MessageList_find(void *, const Name &);
void MessageList_remove(void *, const Name &);
void _ZdlPv(void *);
}

extern "C" int MessagePipe_take(Owner *self, const Name &key)
{
    Name name = key;
    Entry *item = MessageList_find(&self->items->root, name);
    if (item) {
        MessageList_remove(&self->items->root, name);
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
