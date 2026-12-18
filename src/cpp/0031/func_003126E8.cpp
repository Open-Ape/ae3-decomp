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
extern char D_006B1240[];
void func_002762BC(void *, s32);
void func_00277118(void *, u32, f32);
}

extern "C" Hook *func_003126E8(Owner *owner)
{
    Hook *h = (Hook *)operator new(sizeof(Hook));
    void *model = owner->model;

    h->vtbl = D_006B1240;
    h->owner = owner;
    func_002762BC(model, 13);
    func_00277118(model, 0, 0.2f);
    return h;
}
