#include "common.h"

/* Each event has a 32-byte header followed by 48-byte records. */
struct Item { u8 data[48]; };
struct Event { u8 pad[16]; f32 start, end; s32 count, pad1C; };
struct Receiver {
    virtual void enter(Event *, Item *);
    virtual void leave(Event *, Item *);
    virtual void update(Event *, Item *);
};
struct Header { u8 pad[0x24]; s32 count; };
struct Stream { Header *header; u32 pad; Event *events; };
struct Source { u8 pad[0x28]; Stream stream; };
struct Entry { void *vt; Source *source; };
struct List { u8 pad[0x14]; Entry **entries; };

extern "C" void func_0050F438(List *self, s32 index, Receiver *receiver, f32 time, f32 delta)
{
    Source *source = self->entries[index]->source;
    Stream *s = &source->stream;
    if (!s->header)
        return;
    Event *e = source->stream.events;
    for (s32 i = 0; i < s->header->count; ++i) {
        Item *items = (Item *)(e + 1);
        f32 first = time * 60.0f;
        f32 last = first + delta * 60.0f;
        if (first <= e->start && e->start < last)
            receiver->enter(e, items);
        if (e->end >= 0.0f && first <= e->end) {
            if (e->end < last)
                receiver->leave(e, items);
            else if (e->start <= first)
                receiver->update(e, items);
        }
        e = (Event *)(items + e->count);
    }
}
