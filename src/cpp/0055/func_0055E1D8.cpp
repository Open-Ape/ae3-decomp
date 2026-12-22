#include "common.h"

struct Owner;
struct Source { u8 pad0[0x48]; s128 *data; };

extern "C" {
extern const u8 D_006B0EA0[];
void func_00441F40(void *);
void func_0031495C(void *);
void func_003150D0(void **, const s128 *);
void func_00314AE0(void **, void *);
}

inline void *operator new(unsigned int, void *place) { return place; }

struct Handle {
    void *data;
    Handle() : data(0) {}
};
struct Part {
    u8 data[0x60];
    Part() { func_00441F40(this); }
};
struct Slot {
    void *value;
    Slot() { func_0031495C(this); }
};

/* The owner reference is bound before the function table is stored. */
struct Base {
    const void *table;
    Owner &owner;
    Base(Owner &o) : owner(o) { table = D_006B0EA0; }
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
        func_003150D0(&handle.data, source->data);
        func_00314AE0(&slot.value, source->data + 2);
    }
};

extern "C" void func_0055E1D8(void *self, Owner &owner, Source *source) {
    new (self) Object(owner, source);
}
