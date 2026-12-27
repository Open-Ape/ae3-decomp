#include "common.h"

struct Owner;
struct Source { u8 pad0[0x48]; s128 *data; };

extern "C" {
extern const u8 monkey_CursedProcess_vtable[];
void Matrix_construct(void *);
void TriggerWatch_construct(void *);
void SnapWatch_setName(void **, const s128 *);
void TriggerWatch_setName(void **, void *);
}

inline void *operator new(unsigned int, void *place) { return place; }

struct Handle {
    void *data;
    Handle() : data(0) {}
};
struct Part {
    u8 data[0x60];
    Part() { Matrix_construct(this); }
};
struct Slot {
    void *value;
    Slot() { TriggerWatch_construct(this); }
};

/* The owner reference is bound before the function table is stored. */
struct Base {
    const void *table;
    Owner &owner;
    Base(Owner &o) : owner(o) { table = monkey_CursedProcess_vtable; }
};

struct Object : Base {
    u8 pad8[8];
    Handle handle;      /* 0x10 */
    u8 pad14[0xC];
    Part part;          /* 0x20 */
    Slot slot;          /* 0x80 */
    s32 field84;
    s32 field88;
    bool field8C;

    Object(Owner &o, Source *source) : Base(o) {
        field84 = 0;
        field88 = 0;
        field8C = false;
        SnapWatch_setName(&handle.data, source->data);
        TriggerWatch_setName(&slot.value, source->data + 2);
    }
};

/* Constructor: takes the name of the mark to be fixed to and of the trigger from the first path sequence. */
extern "C" void monkey_CursedProcess_construct(void *self, Owner &owner, Source *source) {
    new (self) Object(owner, source);
}
