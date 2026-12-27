#include "common.h"

struct Name { u128 a, b; };
struct Entry {
    Name key;
    u128 words[4];
    float value;
    u8 gap[12];
    u128 payload[7];
};
struct Table { int count; int root; };
struct Owner { void *table; Table *items; };
extern "C" {
Entry *MessageList_find(void *, const Name &);
void MessageList_remove(void *, const Name &);
void _ZdlPv(void *);
}

/* Removes the message with the given name and hands out the vector in it; returns 0 if no such message waits. */
extern "C" int MessagePipe_takeVector(Owner *self, const Name &key, u128 *out)
{
    Name name = key;
    Entry *item = MessageList_find(&self->items->root, name);
    if (item) {
        MessageList_remove(&self->items->root, name);
        out[0] = item->payload[0];
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
