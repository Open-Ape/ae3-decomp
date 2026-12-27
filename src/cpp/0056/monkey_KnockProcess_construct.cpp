#include "common.h"

struct State {
    void *table, *owner;
    s128 key;
    int mode;
    bool flag;
    float value;
    int f2C;
    u8 pad[0x24];
    int f54;
    u8 gap[0x28];
    int f80;
};
extern "C" {
extern int D_0064991C;
extern u8 monkey_KnockProcess_vtable[];
}

extern "C" void monkey_KnockProcess_construct(State *self, void *owner, s128 key, int mode, float value)
{
    self->table = monkey_KnockProcess_vtable;
    self->owner = owner;
    self->key = key;
    /* matching device: initialize the boolean before computing its destination address. */
    bool active = false;
    __asm__("" : : "r"(active));
    self->mode = mode;
    /* matching device: keep the flag pointer in t5 across the branch. */
    register bool *flag asm("t5") = &self->flag;

    if (!mode && ((D_0064991C ^ 2) == 0 || (D_0064991C ^ 5) == 0))
        active = true;
    *flag = active;
    self->value = value;
    self->f2C = 0;
    self->f54 = 0;
    self->f80 = 0;
}
