// Runs the callback of the owner's current slot. A slot holds either a plain function that takes the owner or a
// pointer to member with the object to call it on.
#include "common.h"

struct Target;
struct Owner;
typedef void (Target::*Method)(Owner *);

enum Kind { KIND_FUNCTION, KIND_NONE, KIND_METHOD };

struct Slot {
    union {
        Method method;
        void (*function)(Owner *);
    };
    Target *target;
    s32 pad;
};

struct Owner {
    u8 pad0[0x40];
    s32 current;
    u8 pad44[0x264 - 0x44];
    Kind kind[8];
    Slot slot[8];
};

extern "C" void func_0025B36C(Owner *self)
{
    s32 i = self->current;
    switch (*(self->kind + i)) {
    case KIND_FUNCTION:
        // The parentheses matter: they keep the index expression ahead of the base address.
        (self->slot[i].function)(self);
        break;
    case -1:
        break;
    case KIND_METHOD: {
        Slot *slot = &self->slot[i];
        (slot->target->*slot->method)(self);
        break;
    }
    }
}
