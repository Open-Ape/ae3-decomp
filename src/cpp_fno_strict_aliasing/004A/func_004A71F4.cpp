#include "common.h"
#include "m2c_macros.h"

/* matching device: preserve guard and member aliasing with -fno-strict-aliasing */
struct Entry { void *table; void *target; };
struct Owner {
    int id;
    M2C_UNK **resource;
    Entry *active;
    u8 pad[0x3F20 - 12];
    Entry local;
};
extern "C" {
extern s8 D_0072CE70;
extern Entry D_0072CEB8;
extern u8 D_006A80F8[], D_006A80E0[];
M2C_UNK **func_004AF940();
void func_004AF990(void *, Owner *);
}

// Selects the entry, or the shared empty one (set up on first use) when there is none.
static inline void SetActive(Owner *self, Entry *entry)
{
    if (!D_0072CE70) {
        D_0072CEB8.table = D_006A80F8;
        D_0072CE70 = 1;
    }
    Entry *selected = entry ? entry : &D_0072CEB8;
    self->active = selected;
}

extern "C" void func_004A71F4(Owner *self)
{
    self->id = 0;
    SetActive(self, 0);
    self->resource = func_004AF940();
    func_004AF990((u8 *)self + 0x10, self);
    self->local.target = (u8 *)self + 0x40;
    self->local.table = D_006A80E0;
    SetActive(self, &self->local);
}
