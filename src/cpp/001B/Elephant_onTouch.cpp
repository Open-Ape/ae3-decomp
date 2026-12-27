#include "common.h"

/* Inferred from the five quadwords copied to the handler and the callback slots. */
struct Event {
    s128 position;
    s128 zero;
    f32 value;
    s128 key;
    s64 serial;
};

extern s64 D_006A2F28;
struct Body { u8 pad[0x50]; s128 position; };
extern s128 D_006D5600;
struct Source;
struct Target;
struct SourceMethods { u8 pad[8]; s32 (*type)(Source *); };
struct TargetMethods { u8 pad[0x18]; s32 (*send)(Target *, s32, s32, Event *); };
struct Source { SourceMethods *methods; };
struct Target { TargetMethods *methods; };
struct Argument { u8 pad[4]; Source *object; };
struct Handler {
    u8 pad[4];
    s32 id;
    u8 pad8[0x20];
    Body *body;
    u8 pad2C[0x310 - 0x2C];
    Event event;
};

/* Hits whatever the elephant robot touches with a power of 10, but only while it is rushing. */
extern "C" void Elephant_onTouch(Handler *self, Argument *arg, Target *target)
{
    Source *obj = arg->object;
    if (obj->methods->type(obj) == 9) {
        Event event;
        /* matching device: retain the serial until both payload fields have been set. */
        Event *out = &event;
        event.position = self->body->position;
        event.zero = 0;
        s64 serial = D_006A2F28++;
        event.key = D_006D5600;
        event.value = 10.0f;
        out->serial = serial;
        self->event = event;
        if (target)
            target->methods->send(target, self->id, 0, &self->event);
    }
}
