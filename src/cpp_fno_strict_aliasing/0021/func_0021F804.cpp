/* matching device: -fno-strict-aliasing for instruction scheduling and register allocation. */
#include "common.h"

struct Item;
struct L_004E3D10 {
    void *head;
    void remove(Item *const &value);
};

struct S_0021F804 {
    s32 pad;
    L_004E3D10 *list;
};

extern "C" void func_0021F804(S_0021F804 *self, Item *value)
{
    /* matching device: keep the argument in t7 until its stack copy is made. */
    register Item *v asm("t7") = value;
    __asm__("" : "+r"(v) : : "memory");
    Item *copy = v;
    self->list->remove(copy);
}
