/* matching device: -fforce-addr keeps the slot address computed from the index in the loop. */
// func_0023FB28: destructor of a palette, the base of the class whose vtable is at 0x006AEB80. Its own code does not
// store a vtable pointer, so the class is declared without virtual functions here. (placeholder names)
#include "common.h"

/* A buffer and its number in the manager. A negative number is not released. */
struct Slot {
    void *data;
    s32 id;
};

struct B_0023FB28 {
    void *vtable;
    Slot slots[2];
    s32 current, field18;
    bool large, active, dirty;
    ~B_0023FB28();
};

extern "C" {
s32 *func_0028A31C(void);
/* matching device: the definition takes only the manager and the number; this caller also passes the data. */
void func_0028A7E8(s32 *, s32, void *);
void func_0036EDE8(void *);
}

B_0023FB28::~B_0023FB28()
{
    if (active) {
        s32 *manager = func_0028A31C();
        for (s32 i = 0; i < 2; i++) {
            if (slots[i].id >= 0)
                func_0028A7E8(manager, slots[i].id, slots[i].data);
        }
        if (slots[0].data)
            func_0036EDE8(slots[0].data);
        active = false;
    }
}
