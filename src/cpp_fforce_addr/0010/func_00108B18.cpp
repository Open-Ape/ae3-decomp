#include "common.h"

struct Item {
    u128 q[8];
    Item() {}
    Item(const Item &v) {
        q[0] = v.q[0];
        q[1] = v.q[1];
        q[2] = v.q[2];
        q[3] = v.q[3];
        q[4] = v.q[4];
        q[5] = v.q[5];
        q[6] = v.q[6];
        q[7] = v.q[7];
    }
};
struct List { s32 count; u8 pad[12]; Item slots[1]; };
/* matching device: -fforce-addr keeps the destination index separate from the list base. */
extern "C" void func_00108B18(List *self, const Item &value)
{
    Item copy(value);
    Item &dst = ((List *)((self->count++ << 7) + (s32)self))->slots[0];
    dst = copy;
    /* matching device: finish the preceding accesses here. */
    __asm__ volatile("" : : : "memory");
}
