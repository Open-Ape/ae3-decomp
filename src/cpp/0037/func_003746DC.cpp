#include "common.h"
#include "mmi.h"

struct Name {
    u128 a, b;
};

/* Two cleared names. */
struct NamePair {
    Name first, second;
    NamePair()
    {
        second.a = 0;
        second.b = 0;
        first.a = 0;
        first.b = 0;
    }
};

/* The effect to start and the part it follows. The second pair is the text of a bone, left empty here. */
struct Request {
    NamePair names;
    NamePair bone;
};

struct Value {
    u8 pad0[0x10];
    f32 fraction;
};

struct Node {
    struct Methods {
        void *pad[2];
        Value *(*get)(Node *, u128);
    } *vt;
};

/* One effect that starts when the playback time of a part crosses its mark. Names are two quadwords. */
struct Event {
    u128 effect[2];
    u8 pad20[0x30];
    u128 part[2];
    f32 mark, direction;
    u8 pad78[4];
    f32 last;
};

/* A queue of the running effects precedes the event list. */
struct Events {
    u8 queue[0x2C];
    s32 count;
    Event event[1];

    bool named(s32 i) const
    {
        bool empty = EQ128_ZERO(event[i].part[0]) && EQ128_ZERO(event[i].part[1]);
        return !empty;
    }
};

struct Emitter {
    u8 pad0[0x10];
    Name owner;
    Events *events;
};

extern "C" {
extern u128 D_00718190;
Node *entities_find_0020B130(const Name *);
Node *entities_find_0020B150(const u128 *);
void func_0037437C(Emitter *);
void SeEntityHolder_kick(Emitter *, Request *, Node *);
}

extern "C" void func_003746DC(Emitter *arg)
{
    /* matching device: declaring the counter before the receiver keeps their setup order. */
    s32 i;
    Emitter *self = arg;

    for (i = 0; i < self->events->count; i++) {
        Events *events = self->events;
        Event &event = events->event[i];

        if (!events->named(i))
            continue;
        Node *node = entities_find_0020B150(events->event[i].part);
        if (!node)
            continue;
        Value *value = node->vt->get(node, D_00718190);
        if (!value)
            continue;

        f32 now = value->fraction;
        if (now == 0.0f)
            func_0037437C(self);

        if (events->event[i].last >= 0.0f) {
            bool forward = false, backward = false;
            if (events->event[i].last < events->event[i].mark && events->event[i].mark <= now)
                forward = true;
            if (now < event.mark && event.mark <= event.last)
                backward = true;

            /* The sign of direction selects one way. Zero accepts both. */
            bool fire = false;
            if (event.direction == 0.0f) {
                if (backward || forward)
                    fire = true;
            } else if (event.direction > 0.0f) {
                if (forward)
                    fire = true;
            } else if (event.direction < 0.0f) {
                if (backward)
                    fire = true;
            }

            if (fire) {
                Request request;
                request.names.first.a = event.effect[0];
                request.names.first.b = event.effect[1];
                request.names.second.a = event.part[0];
                request.names.second.b = event.part[1];
                Node *owner = entities_find_0020B130(&self->owner);
                if (owner)
                    SeEntityHolder_kick(self, &request, owner);
            }
        }
        event.last = now;
        /* matching device: two more uses give the event pointer the first saved register. */
        asm("" : : "r"(&event), "r"(&event));
    }
}
