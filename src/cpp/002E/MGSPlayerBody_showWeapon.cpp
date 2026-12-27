#include "common.h"

struct Name {
    u128 a, b;
    Name(const Name &other) { __builtin_memcpy(this, &other, sizeof(Name)); }
};

struct Entry { s16 a, b, c; };
struct Self {
    u8 pad[0x1D0];
    Entry entries[4];
    u8 pad1E8[0x520];
    s32 index;
#ifdef VERSION_SCPS_15096
    u8 pad70C[0x48];
#else
    u8 pad70C[0x50];
#endif
    s32 attachment;
};

extern "C" {
s32 Puppet_showAttached(Self *, Name, s32);
s32 Model_showAttached(s32, Name, s32);
extern Name D_006FFE20, D_006FFE40, D_006FFE60, D_006FFE80;
extern Name D_006FFEA0, D_006FFEC0, D_006FFEE0, D_006FFF00;
extern Name D_006FFF20, D_006FFF40, D_006FFF60, D_006FFF80;
extern Name D_006FFFA0, D_006FFFC0, D_006FFFE0, D_00700000;
extern Name D_00700020, D_00700040, D_00700060, D_00700080;
extern Name D_007000A0, D_007000C0, D_007000E0, D_00700100;
extern Name D_00700120, D_00700140;
}

static inline bool active(const Entry &e)
{
    if (e.b > 0 && e.a <= 0) return false;
    return true;
}

/* Shows the chosen weapon in the hands of both player models and hides the others; an empty bomb slot shows no bomb. */
extern "C" void MGSPlayerBody_showWeapon(Self *self)
{
    if (self->index == 0) {
        Puppet_showAttached(self, D_006FFE20, 0);
        Model_showAttached(self->attachment, D_006FFE40, 0);
        Puppet_showAttached(self, D_006FFE60, 0);
        Model_showAttached(self->attachment, D_006FFE80, 0);
        Puppet_showAttached(self, D_006FFEA0, 0);
        Model_showAttached(self->attachment, D_006FFEC0, 0);
    } else if (self->index == 1) {
        Puppet_showAttached(self, D_006FFEE0, 1);
        Model_showAttached(self->attachment, D_006FFF00, 1);
        Puppet_showAttached(self, D_006FFF20, 0);
        Model_showAttached(self->attachment, D_006FFF40, 0);
        Puppet_showAttached(self, D_006FFF60, 0);
        Model_showAttached(self->attachment, D_006FFF80, 0);
    } else if (self->index == 2) {
        Puppet_showAttached(self, D_006FFFA0, 0);
        Model_showAttached(self->attachment, D_006FFFC0, 0);
        Puppet_showAttached(self, D_006FFFE0, 0);
        Model_showAttached(self->attachment, D_00700000, 0);
        Puppet_showAttached(self, D_00700020, 1);
        Model_showAttached(self->attachment, D_00700040, 1);
    } else if (self->index == 3) {
        Puppet_showAttached(self, D_00700060, 0);
        Model_showAttached(self->attachment, D_00700080, 0);
        Puppet_showAttached(self, D_007000A0, 1);
        Model_showAttached(self->attachment, D_007000C0, 1);
        Puppet_showAttached(self, D_007000E0, 0);
        Model_showAttached(self->attachment, D_00700100, 0);
        if (!active(self->entries[self->index])) {
            Puppet_showAttached(self, D_00700120, 0);
            Model_showAttached(self->attachment, D_00700140, 0);
        }
    }
}
