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

/* Removes the message with the given name and hands out the place in the world in it: position, rotation, scale and
 * matrix; nobody calls it. */
extern "C" int MessagePipe_takeTransform(Owner *self, const Name &key, u128 *out)
{
    Name name = key;
    Entry *item = MessageList_find(&self->items->root, name);
    if (item) {
        MessageList_remove(&self->items->root, name);
        out[0] = item->payload[0];
        out[1] = item->payload[1];
        out[2] = item->payload[2];
        out[3] = item->payload[3];
        out[4] = item->payload[4];
        out[5] = item->payload[5];
        out[6] = item->payload[6];
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
