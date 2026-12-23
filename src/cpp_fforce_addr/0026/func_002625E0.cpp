/* matching device: -fforce-addr keeps the field addresses across calls. */
#include "common.h"

/* Inferred from the name lookups, eight-byte table stride and final flag store. */
struct Name { u128 lo, hi; };
struct FlagEntry { const char *name; u32 mask; };
struct FlagState {
    u8 pad[0x40];
    void *manager;
    u8 pad44[0x5C];
    u8 data[6];
    bool active;
};

extern "C" {
extern const char D_006EC4F0[], D_006EC500[];
extern FlagEntry D_00649698[];
Name Octaword_fromText(const char *);
void func_00266A80(const Name &, s32 *, f32);
void func_0026B3FC(void *, const Name &, s32);
void func_002601BC(void *, s32 *, f32);
}

extern "C" void func_002625E0(FlagState *self, f32 time)
{
    s32 value = 0;
    func_00266A80(Octaword_fromText(D_006EC4F0), &value, time);
    if (!value)
        func_00266A80(Octaword_fromText(D_006EC500), &value, time);
    if (!value)
        value = 1;

    for (u32 i = 0; i < 8; ++i) {
        FlagEntry &entry = D_00649698[i];
        Name name = Octaword_fromText(entry.name);
        /* The one-based shift assumes a flag number from 1 through 32. */
        u32 mask = 1u << (value - 1);
        func_0026B3FC(self->manager, name, (entry.mask & mask) != 0);
    }
    func_002601BC(self->data, &value, time);
    self->active = value != 0;
}
