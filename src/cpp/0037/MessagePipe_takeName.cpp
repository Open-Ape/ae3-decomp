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

extern "C" int MessagePipe_takeName(Owner *self, const Name &key, u128 *out)
{
    Name name = key;
    Entry *item = MessageList_find(&self->items->root, name);
    if (item) {
        MessageList_remove(&self->items->root, name);
        out[0] = item->words[0];
        out[1] = item->words[1];
        _ZdlPv(item);
        --self->items->count;
        return 1;
    }
    return 0;
}
