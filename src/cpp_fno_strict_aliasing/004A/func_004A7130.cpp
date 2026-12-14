#include "common.h"

struct Entry { void *table; void *target; };
struct Owner {
    int id;
    void **resource;
    Entry *active;
    u8 pad[0xBE0 - 12];
    Entry local;
};
extern "C" {
extern s8 D_0072C880;
extern Entry D_0072CD18;
extern u8 D_006A81D0[], D_006A81B8[];
void **func_004A9DA0();
void func_004A9DF0(void *, Owner *);
}

// Selects the entry, or the shared empty one (set up on first use) when there is none.
static inline void SetActive(Owner *self, Entry *entry)
{
    if (!D_0072C880) {
        D_0072CD18.table = D_006A81D0;
        D_0072C880 = 1;
    }
    Entry *selected = entry ? entry : &D_0072CD18;
    self->active = selected;
}

extern "C" void func_004A7130(Owner *self)
{
    self->id = 0;
    SetActive(self, 0);
    self->resource = func_004A9DA0();
    func_004A9DF0((u8 *)self + 0x10, self);
    self->local.target = (u8 *)self + 0x3C;
    self->local.table = D_006A81B8;
    SetActive(self, &self->local);
}
