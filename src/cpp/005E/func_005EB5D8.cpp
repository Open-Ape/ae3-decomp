#include "common.h"

/* Layout inferred from the 0x210 stride and the two fields set after each lookup. */
struct LookupName { s128 lo, hi; };
struct ModelEntry {
    u8 pad[0x20];
    s32 index;
    void *model;
    u8 pad28[0x1E8];
};
struct ModelSlots {
    u8 pad[0x1B8];
    void *owner;
    u8 pad1BC[0x134];
    ModelEntry entries[4];
};

extern "C" {
extern const LookupName D_00719AC0, D_00719AE0, D_00719B00, D_00719B20, D_00719B40;
void *func_0037F3E4(void *);
void *func_00268AA4(void *);
s32 func_00256444(void *, const LookupName &);

void func_005EB5D8(ModelSlots *self)
{
    for (s32 i = 0; i < 4;) {
        ModelEntry *entry = &self->entries[i];
        LookupName name;
        if (i == 0)
            name = D_00719AC0;
        else if (i == 1)
            name = D_00719AE0;
        else if (i == 2)
            name = D_00719B00;
        else if (i == 3)
            name = D_00719B20;
        else
            name = D_00719B40;
        ++i;
        /* matching device: keep the name copy and loop increment ahead of the owner lookup. */
        __asm__ volatile("" : : "r"(i), "m"(name) : "memory");
        entry->model = func_00268AA4(func_0037F3E4(self->owner));
        entry->index = func_00256444(entry->model, name);
    }
}
}
