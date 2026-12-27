#include "common.h"

/* Layout inferred from the model load and the two stores to the new object. */
struct Owner {
    u8 pad[0x14];
    void *model;
};

struct Hook {
    char *vtbl;
    Owner *owner;
};

extern "C" {
extern char monkey_HeldProcess_vtable[];
void Puppet_setContext(void *, s32);
void Puppet_setRate(void *, u32, f32);
}

extern "C" Hook *monkeyProcess_createHeld(Owner *owner)
{
    Hook *h = (Hook *)operator new(sizeof(Hook));
    void *model = owner->model;

    h->vtbl = monkey_HeldProcess_vtable;
    h->owner = owner;
    Puppet_setContext(model, 13);
    Puppet_setRate(model, 0, 0.2f);
    return h;
}
