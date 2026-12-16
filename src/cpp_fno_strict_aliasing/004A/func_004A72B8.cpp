#include "common.h"
#include "m2c_macros.h"

/* matching device: preserve guard and member aliasing with -fno-strict-aliasing */
struct Entry { void *table; void *target; };
struct Owner {
    int id;
    M2C_UNK **resource;
    Entry *active;
    u8 pad[0x19B0 - 12];
    Entry local;
};
extern "C" {
extern s8 D_0072D208;
extern Entry D_0072CF50;
extern u8 D_006A80C8[], D_006A80B0[];
M2C_UNK **func_004B06F4();
void func_004B0744(void *, Owner *);
}

// Selects the entry, or the shared empty one (set up on first use) when there is none.
static inline void SetActive(Owner *self, Entry *entry)
{
    if (!D_0072D208) {
        D_0072CF50.table = D_006A80C8;
        D_0072D208 = 1;
    }
    Entry *selected = entry ? entry : &D_0072CF50;
    self->active = selected;
}

extern "C" void func_004A72B8(Owner *self)
{
    self->id = 0;
    SetActive(self, 0);
    self->resource = func_004B06F4();
    func_004B0744((u8 *)self + 0x10, self);
    self->local.target = (u8 *)self + 0x28;
    self->local.table = D_006A80B0;
    SetActive(self, &self->local);
}
